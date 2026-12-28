// =============================================================================
// des_container_main.cpp — one node of des_split per container
// =============================================================================
//
// This file plays the part des_split.ino plays on an ESP32: it picks the
// deployment, brings the link up and calls split_setup() / split_loop().
// Everything else — the split key, the moves, the rows, the audit record —
// is engine/des_split.h. Four things are specific to a container:
//
//   1. The deployment comes from the environment, the same image serving
//      every node: the plant (DES_NODE=0) or a supervisor node (1..M).
//
//   2. The node's identity key is read at START-UP from a Docker secret that
//      only its container mounts, so no image layer holds a private key; the
//      public keys of every node come from another secret.
//
//   3. The cost of the ESP32-S3 can be emulated during the steps (section 3
//      below; off by default): every scalar multiplication and every point
//      addition the engine asks for then takes at least what it takes on the
//      board, and frames are paced as the board paces them.
//
//   4. A container has to END. After the run the node keeps answering its
//      peers for DES_LINGER_MS, then prints one machine-readable line
//      (@@RESULT {...}) and exits with a status that says how it went.
//
// Environment:
//   DES_NODE           0: the plant; 1 .. DES_SUP_NODES: a supervisor node (or argv[1])
//   DES_SUP_NODES      M, the number of supervisor nodes
//   DES_FAMILY         MONO, LMOD, LMOD_RED or LOC (the localized controllers, supervisor_loc_*.h)
//   DES_POOL_STEPS     steps whose encryptions of zero a node draws at boot (0: the whole run);
//                      the stock is then topped up between events
//   DES_RERAND         1: every cell re-randomized at every step
//   DES_CONSTWORK      1: the same point additions at every step, whatever the event
//   DES_CHANGED_ROWS   1: only the rows of the controllers the event moved (fewer rows; shows more)
//   DES_LOCAL_EVENTS   1 (default): a node is told only the events of its own alphabet
//   DES_SIGN_EVERY     a node signs its record every so many steps, and at boot and at the end (default 10;
//                      1: every step); the hash chain is checked by the plant at every step
//   DES_DUMP           1: a node prints a fingerprint of its cells after every step (a test)
//   DES_CORES          the plant's units: 1 core each (default), or 2 (two zero tests or a test and a
//                      signature check at once; an upper bound for the ESP32-S3, whose two cores
//                      share one big-number accelerator)
//   DES_NODE_MAP       the node of each factor, e.g. "1,1,2,2,3,3,4" (default: contiguous blocks)
//   DES_STEPS          0: the trace of the header; N: the planner draws N steps
//   DES_SEED           the planner's seed
//   DES_ID_FILE        this node's identity private key (default /run/secrets/id)
//   DES_PUBS_FILE      every node's identity public key, one line per node (default /run/secrets/pubs)
//   DES_EMU_MUL_MS     cost of a scalar multiplication on the ESP32-S3, emulated in the steps (0: off)
//   DES_EMU_ADD_MS     cost of every point addition, likewise (0: off; the coarser model)
//   DES_EMU_ROW_MS, DES_EMU_ADDJ_MS, DES_EMU_ZT_MS, DES_EMU_RR_MS
//                      the rest of a row, a point in a sum, a zero test, a re-randomized cell (section 3)
//   DES_PACE_US        pause after every frame sent (default 200; the ESP32 pauses 1000)
//   DES_LOSS_PCT       percentage of the received frames dropped on purpose (a test of the resends)
//   DES_RECORD         a file: every frame sent and received is written to it, for the audit
//   DES_RUN_TIMEOUT_S  watchdog (default 7200)
//   DES_LINGER_MS      how long the node keeps answering after the run (default 5000)
//
// Build (the Dockerfile does it once per header):
//   g++ -std=c++17 -O2 -Iengine -DDES_DATA_HEADER='"supervisor_data_fms.h"'
//       -o des_node_fms src/des_container_main.cpp
//       -Wl,--wrap=mbedtls_ecp_mul -Wl,--wrap=mbedtls_ecp_muladd -l:libmbedcrypto.a
//
// Exit status: 0 = every step ran and every decision matched the oracle
//              1 = ran to the end, but a decision did not match
//              2 = halted (the reason is in the log and in the result line)
//              3 = configuration error (key, deployment)
//              4 = watchdog: the run did not finish in DES_RUN_TIMEOUT_S
// =============================================================================

#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <atomic>
#include <string>
#include <vector>

#ifndef DES_DATA_HEADER
#define DES_DATA_HEADER "supervisor_data_cluster_tool_2.h"
#endif

#include "des_split.h"

// ── 1. platform: the multicast interface and the identity keys ──────────────
// $DES_IFACE_IP when set, else the first non-loopback, multicast-capable IPv4
// that is up — in a container attached to one network, that is eth0.
static uint32_t des_local_ipv4() {
    if (const char* env = getenv("DES_IFACE_IP")) return inet_addr(env);
    struct ifaddrs* ifa = nullptr;
    if (getifaddrs(&ifa) != 0) return htonl(INADDR_ANY);
    uint32_t found = htonl(INADDR_ANY);
    for (struct ifaddrs* p = ifa; p; p = p->ifa_next) {
        if (!p->ifa_addr || p->ifa_addr->sa_family != AF_INET) continue;
        if (!(p->ifa_flags & IFF_UP) || (p->ifa_flags & IFF_LOOPBACK)) continue;
        if (!(p->ifa_flags & IFF_MULTICAST)) continue;
        found = ((struct sockaddr_in*)p->ifa_addr)->sin_addr.s_addr;
        break;
    }
    freeifaddrs(ifa);
    return found;
}

static std::string g_priv;
static std::vector<std::string> g_pubs;
static std::string g_auditor;
static const char* des_auditor_pub() { return g_auditor.c_str(); }
static const char* des_id_priv() { return g_priv.c_str(); }
static const char* des_id_pub(int node) { return node < (int)g_pubs.size() ? g_pubs[node].c_str() : ""; }

static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
static bool read_lines(const char* path, std::vector<std::string>& out) {
    FILE* f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "[key] cannot open %s: %s (scripts/make_keys.py makes the keys)\n", path, strerror(errno));
        return false;
    }
    char buf[512];
    while (fgets(buf, sizeof(buf), f)) { std::string t = trim(buf); if (!t.empty() && t[0] != '#') out.push_back(t); }
    fclose(f);
    return true;
}
static bool load_keys() {
    const char* id = getenv("DES_ID_FILE");
    const char* pubs = getenv("DES_PUBS_FILE");
    std::vector<std::string> v;
    if (!read_lines(id ? id : "/run/secrets/id", v) || v.empty()) return false;
    g_priv = v[0];
    v.clear();
    if (!read_lines(pubs ? pubs : "/run/secrets/pubs", v)) return false;
    for (const std::string& s : v)
        if (s.compare(0, 8, "auditor ") == 0) g_auditor = trim(s.substr(8)); else g_pubs.push_back(s);
    if (g_auditor.empty()) fprintf(stderr, "[key] pubs lacks the auditor's key: make the keys again (scripts/make_keys.py)\n");
    return !g_auditor.empty();
}

static uint32_t env_u32(const char* name, uint32_t dflt) {
    const char* v = getenv(name);
    return (v && *v) ? (uint32_t)strtoul(v, nullptr, 10) : dflt;
}
static double env_ms(const char* name) {
    const char* v = getenv(name);
    return (v && *v) ? atof(v) : 0.0;
}

// ── 2. the operations of the engine, counted ────────────────────────────────
// The link wraps the engine's calls to mbedtls_ecp_mul (a scalar
// multiplication) and mbedtls_ecp_muladd (a point addition when both scalars
// are 1, as pt_add() calls it; a signature check otherwise); the engine is not
// touched. Counted apart between events ([0]) and in a step ([1]).
static std::atomic<uint64_t> g_n_mul[2], g_n_add[2], g_n_ver[2];   // the plant's units count from their threads

// ── 3. emulate the ESP32-S3 in the steps (OFF by default) ───────────────────
// A step on the boards costs what its operations cost there. With
// DES_EMU_MUL_MS set, every scalar multiplication made during a step takes at
// least that (113.6 ms on P-256, PHE-SCT); the engine reports the rest of each
// operation (g_emu), which takes at least, on top of its multiplication:
//   a row of n cells summed     DES_EMU_ROW_MS + 2 (n - 1) DES_EMU_ADDJ_MS
//   a zero test                 DES_EMU_ZT_MS
//   a cell merged from n        DES_EMU_RR_MS + 2 (n - 2) DES_EMU_ADDJ_MS
//   a cell re-randomized        DES_EMU_RR_MS
// The boards keep a sum in Jacobian coordinates, one normalization at the
// end: DES_EMU_ADDJ_MS = 0.38 ms per point added and DES_EMU_ROW_MS = 15.9 ms
// fit the rows of PHE-SCT (133.5 ms with 5.3 cells on average for the
// 2-cluster tool, 162.5 ms with 43.5 for the 3-cluster tool); a zero test took
// 124.3 ms (DES_EMU_ZT_MS = 10.7) and re-randomizing a cell 17.7 ms
// (DES_EMU_RR_MS). The signing of a step's record by a node (a multiplication)
// and its check by the plant's unit (a double multiplication, as two) are
// charged too, although they happen between events, as on the boards (t_emu).
// DES_EMU_ADD_MS charges every point addition instead (the
// older, coarser model; 0 by default). Only the steps are emulated: the boot and
// the stock run at this machine's speed and are converted from their counts
// (scripts/summarize.py). Sleeping, not spinning: a board has a core of its
// own, and nodes spinning on a laptop with fewer free cores would measure
// contention instead of the board.
static uint32_t g_emu_mul_us = 0, g_emu_add_us = 0;
static double   g_emu_row_ms = 0, g_emu_addj_ms = 0, g_emu_zt_ms = 0, g_emu_rr_ms = 0;
static void emulate(uint64_t t0, uint32_t target_us) {
    uint64_t spent = des_micros() - t0;
    if (spent < target_us) des_sleep_us((uint32_t)(target_us - spent));
}
static void emu_op(int what, int n, uint64_t t0) {
    double ms = 0;
    switch (what) {
    // A node's cell is three points (U, V and W = -k_j U), so a row, a merge
    // and a re-randomization add three points per cell, and the fixed part of
    // a row and of a cell, measured on the boards for two points, is taken 1.5
    // times (a conservative choice: the normalizations grow, the frame does not).
    case EMU_ROW:   ms = 1.5 * g_emu_row_ms + 3.0 * (n > 1 ? n - 1 : 0) * g_emu_addj_ms; break;
    case EMU_ZT:    ms = g_emu_zt_ms; break;
    case EMU_MERGE: ms = 1.5 * g_emu_rr_ms + 3.0 * (n > 2 ? n - 2 : 0) * g_emu_addj_ms; break;
    case EMU_RR:    ms = 1.5 * g_emu_rr_ms; break;
    }
    if (ms > 0) emulate(t0, (uint32_t)(ms * 1000.0 + 0.5));
}

extern "C" int __real_mbedtls_ecp_mul(mbedtls_ecp_group* grp, mbedtls_ecp_point* R,
                                      const mbedtls_mpi* m, const mbedtls_ecp_point* P,
                                      int (*f_rng)(void*, unsigned char*, size_t), void* p_rng);
extern "C" int __wrap_mbedtls_ecp_mul(mbedtls_ecp_group* grp, mbedtls_ecp_point* R,
                                      const mbedtls_mpi* m, const mbedtls_ecp_point* P,
                                      int (*f_rng)(void*, unsigned char*, size_t), void* p_rng) {
    uint64_t t0 = des_micros();
    int s = (g_in_step || t_emu) ? 1 : 0;
    int ret = __real_mbedtls_ecp_mul(grp, R, m, P, f_rng, p_rng);
    ++g_n_mul[s];
    if (s && g_emu_mul_us) emulate(t0, g_emu_mul_us);
    return ret;
}
extern "C" int __real_mbedtls_ecp_muladd(mbedtls_ecp_group* grp, mbedtls_ecp_point* R,
                                         const mbedtls_mpi* m, const mbedtls_ecp_point* P,
                                         const mbedtls_mpi* n, const mbedtls_ecp_point* Q);
extern "C" int __wrap_mbedtls_ecp_muladd(mbedtls_ecp_group* grp, mbedtls_ecp_point* R,
                                         const mbedtls_mpi* m, const mbedtls_ecp_point* P,
                                         const mbedtls_mpi* n, const mbedtls_ecp_point* Q) {
    uint64_t t0 = des_micros();
    int s = (g_in_step || t_emu) ? 1 : 0;
    int ret = __real_mbedtls_ecp_muladd(grp, R, m, P, n, Q);
    if (mbedtls_mpi_cmp_int(m, 1) == 0 && mbedtls_mpi_cmp_int(n, 1) == 0) {
        ++g_n_add[s];
        if (s && g_emu_add_us) emulate(t0, g_emu_add_us);
    } else {
        ++g_n_ver[s];
        if (s && g_emu_mul_us) emulate(t0, 2 * g_emu_mul_us);
    }
    return ret;
}

// ── 4. the transcript, for the audit (DES_RECORD) ───────────────────────────
// Every frame the node sends and every frame it receives, with its time, as
// it is on the wire (encrypted). On the plant, that is the whole run: every
// frame goes from the plant to a supervisor node or back, and a frame the
// plant missed and asked for again is there when it came. The plant cannot
// alter it unseen: every supervisor node signs, at every step, a record of
// what it sent and received. scripts/run.sh gives the plant's to des_audit.
static FILE*    g_rec = nullptr;
static uint64_t g_rec_t0 = 0;
static bool (*g_real_send)(const void*, int);
static bool (*g_real_poll)(void*, int);
static void rec_write(const void* fr) {
    uint64_t t = des_micros() - g_rec_t0;
    fwrite(&t, 8, 1, g_rec); fwrite(fr, 1, DES_FRAME_BYTES, g_rec);
}
static bool rec_send(const void* fr, int len) {
    bool ok = g_real_send(fr, len);
    if (ok && len == DES_FRAME_BYTES) rec_write(fr);
    return ok;
}
static bool rec_poll(void* fr, int len) {
    bool ok = g_real_poll(fr, len);
    if (ok && len == DES_FRAME_BYTES) rec_write(fr);
    return ok;
}
static bool start_record(const char* path) {
    g_rec = fopen(path, "wb");
    if (!g_rec) { fprintf(stderr, "[record] cannot write %s: %s\n", path, strerror(errno)); return false; }
    fwrite("DSPNREC1", 1, 8, g_rec);
    g_rec_t0 = des_micros();
    g_real_send = DES_TRANSPORT_IMPL.send; g_real_poll = DES_TRANSPORT_IMPL.poll;
    DES_TRANSPORT_IMPL.send = rec_send; DES_TRANSPORT_IMPL.poll = rec_poll;
    printf("des_container: recording every frame into %s (DES_RECORD)\n", path);
    return true;
}

static void on_watchdog(int) {
    static const char msg[] = "\n[watchdog] the run did not finish within DES_RUN_TIMEOUT_S, exiting 4\n";
    ssize_t w = write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    (void)w;
    _exit(4);
}

// One line a script can parse, printed last; everything in it comes from the
// engine's counters.
static void print_result(int code) {
    int states = 0; for (const Factor& f : g_F) states += f.n;
    printf("@@RESULT {\"node\":%d,\"role\":\"%s\",\"nodes\":%d,\"family\":\"%s\",\"data\":\"%s\","
           "\"curve\":%d,\"config\":\"%08x\",\"factors\":%d,\"states\":%d,\"rows\":%d,"
           "\"steps\":%u,\"planner\":%s,\"cores\":%d,\"rerand\":%d,\"constwork\":%d,\"changed_rows\":%d,\"local_events\":%d,\"plants_in_nodes\":%d,",
           g_me, g_me == DES_PLANT ? "plant" : "supervisor", NN, family_name(g_dep.family), DES_DATA_HEADER,
           DES_CURVE, (unsigned)g_cfg, (int)g_F.size(), states, (int)g_rows.size(),
           (unsigned)(g_me == DES_PLANT ? p_steps : s_steps), g_dep.steps ? "true" : "false", g_cores,
           g_dep.rerand, g_dep.constwork, g_dep.changed_rows, g_dep.local_events, g_dep.plants_in_nodes);
    if (g_me == DES_PLANT) {
        printf("\"decisions\":\"%s\",\"checked\":%d,\"failed\":%d,\"decisions_checked\":%d,"
               "\"step_ms\":{\"mean\":%.3f,\"sd\":%.3f,\"min\":%.3f,\"max\":%.3f},"
               "\"first_ms\":%.3f,\"zt_ms\":%.3f,\"event_ms\":%.3f,\"rows_tested\":%u,\"clear_us\":%.3f,"
               "\"records\":%u,\"signed\":%u,\"unctrl_ms\":%u,\"unctrl_fired\":%u,\"unctrl_late\":%u,"
               "\"late_mean_ms\":%.3f,\"late_max_ms\":%u,\"wait_ms\":%llu,\"run_ms\":%u,",
               p_fail ? "FAIL" : "PASS", p_pass + p_fail, p_fail, p_checked,
               st_total.mean(), st_total.sd(), st_total.n ? st_total.lo : 0.0, st_total.hi,
               st_first.mean(), st_zt.mean(), p_steps ? (double)(p_t_run - p_wait_ms) / p_steps : 0.0,
               (unsigned)p_rows_tested, p_clear_us, (unsigned)p_records, (unsigned)p_signed,
               (unsigned)g_dep.unctrl_ms, (unsigned)p_unc_fired, (unsigned)p_unc_late,
               p_unc_fired ? (double)p_late_sum / p_unc_fired : 0.0, (unsigned)p_late_max,
               (unsigned long long)p_wait_ms, (unsigned)p_t_run);
    } else if (g_keys_done || s_c.size()) {
        int st = 0; for (int f : my_factors()) st += g_F[f].n;
        printf("\"held\":[");
        for (size_t i = 0; i < my_factors().size(); ++i) printf("%s\"%s\"", i ? "," : "", g_F[my_factors()[i]].name);
        printf("],\"cells\":%d,\"my_rows\":%d,\"deficit\":%d,\"bundle\":%d,\"moved\":%u,\"deficit_used\":%u,"
               "\"move_ms\":%.4f,\"row_ms\":%.4f,\"init_ms\":%.3f,\"pool_ms\":%.3f,\"pool_steps\":%u,"
               "\"items_boot\":%u,\"items_idle\":%u,\"items_idle_ms\":%.4f,\"items_step\":%u,",
               st, my_nrows(), g_node_deficit[g_me], (int)bundle_items(), (unsigned)s_moved, (unsigned)s_deficit_used,
               s_steps ? s_move_us / 1000.0 / s_steps : 0.0, s_row_us / 1000.0 / (s_steps + 1),
               s_init_us / 1000.0, s_pool_us / 1000.0, (unsigned)s_pool_target,
               (unsigned)s_items_boot, (unsigned)s_items_idle,
               s_items_idle ? s_items_idle_us / 1000.0 / s_items_idle : 0.0, (unsigned)s_items_step);
    }
    printf("\"ops\":{\"mul_idle\":%llu,\"add_idle\":%llu,\"ver_idle\":%llu,\"mul_step\":%llu,\"add_step\":%llu,"
           "\"ver_step\":%llu},\"emu_mul_ms\":%.3f,\"emu_add_ms\":%.3f,\"pace_us\":%u,\"loss_pct\":%d,"
           "\"tx\":%u,\"rx\":%u,\"resent\":%u,\"nacks\":%u,\"auth_bad\":%u,\"halt\":\"%s\",\"exit\":%d}\n",
           (unsigned long long)g_n_mul[0].load(), (unsigned long long)g_n_add[0].load(), (unsigned long long)g_n_ver[0].load(),
           (unsigned long long)g_n_mul[1].load(), (unsigned long long)g_n_add[1].load(), (unsigned long long)g_n_ver[1].load(),
           g_emu_mul_us / 1000.0, g_emu_add_us / 1000.0, (unsigned)g_pace_us, g_loss_pct,
           (unsigned)g_tx, (unsigned)g_rx, (unsigned)g_resent, (unsigned)g_nacks, (unsigned)g_auth_bad,
           g_halt ? g_halt_why : "", code);
    fflush(stdout);
}

static int family_of(const char* s) {
    if (!s || !*s || !strcmp(s, "LMOD")) return DES_FAMILY_LMOD;
    if (!strcmp(s, "MONO")) return DES_FAMILY_MONO;
    if (!strcmp(s, "LMOD_RED")) return DES_FAMILY_LMOD_RED;
    if (!strcmp(s, "LOC")) return DES_FAMILY_LOC;
    return -1;
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IOLBF, 0);
    DesDeploy dep; memset(&dep, 0, sizeof(dep));
    dep.node = argc >= 2 ? atoi(argv[1]) : (int)env_u32("DES_NODE", 0);
    dep.sup_nodes = (int)env_u32("DES_SUP_NODES", 1);
    dep.family = family_of(getenv("DES_FAMILY"));
    dep.steps = env_u32("DES_STEPS", 0);
    dep.seed = env_u32("DES_SEED", 1);
    dep.pool_steps = env_u32("DES_POOL_STEPS", 0);
    dep.rerand = env_u32("DES_RERAND", 0) != 0;
    dep.constwork = env_u32("DES_CONSTWORK", 0) != 0;
    dep.changed_rows = env_u32("DES_CHANGED_ROWS", 0) != 0;
    dep.local_events = env_u32("DES_LOCAL_EVENTS", 1) != 0;
    dep.sign_every = env_u32("DES_SIGN_EVERY", 10);
    dep.plants_in_nodes = env_u32("DES_PLANTS_IN_NODES", 0) != 0;
    dep.unctrl_ms = env_u32("DES_UNCTRL_MS", 0);
    g_dump = env_u32("DES_DUMP", 0) != 0;
    g_cores = (int)env_u32("DES_CORES", 1); if (g_cores < 1) g_cores = 1; if (g_cores > 2) g_cores = 2;
    if (dep.family < 0) { fprintf(stderr, "DES_FAMILY must be MONO, LMOD, LMOD_RED or LOC\n"); return 3; }
    if (const char* m = getenv("DES_NODE_MAP"); m && *m) {
        const char* p = m;
        for (int i = 0; *p && i < DES_MAX_FACTORS; ++i) {
            while (*p == ',' || *p == ' ' || *p == '{' || *p == '}') ++p;
            if (!*p) break;
            dep.factor_node[i] = (uint8_t)strtoul(p, (char**)&p, 10);
        }
    }
    if (!load_keys()) return 3;
    g_emu_mul_us = (uint32_t)(env_ms("DES_EMU_MUL_MS") * 1000.0 + 0.5);
    g_emu_add_us = (uint32_t)(env_ms("DES_EMU_ADD_MS") * 1000.0 + 0.5);
    g_emu_row_ms = env_ms("DES_EMU_ROW_MS"); g_emu_addj_ms = env_ms("DES_EMU_ADDJ_MS");
    g_emu_zt_ms = env_ms("DES_EMU_ZT_MS"); g_emu_rr_ms = env_ms("DES_EMU_RR_MS");
    if (g_emu_row_ms > 0 || g_emu_zt_ms > 0 || g_emu_rr_ms > 0) g_emu = emu_op;
    g_pace_us = env_u32("DES_PACE_US", 200);
    g_loss_pct = (int)env_u32("DES_LOSS_PCT", 0);
    uint32_t timeout_s = env_u32("DES_RUN_TIMEOUT_S", 7200);
    if (timeout_s) { signal(SIGALRM, on_watchdog); alarm(timeout_s); }

    printf("des_container: node %d, the plant and %d supervisor node(s), %s, data %s, P-%d\n",
           dep.node, dep.sup_nodes, family_name(dep.family), DES_DATA_HEADER, DES_CURVE);
    if (g_emu_mul_us || g_emu_add_us || g_emu)
        printf("des_container: EMULATING the ESP32-S3 in the steps: a scalar multiplication %.2f ms, a point"
               " addition %.2f ms; a row %.2f ms + %.2f ms per point summed, a zero test %.2f ms, a re-randomized"
               " cell %.2f ms (besides their multiplications); frames paced %u us\n",
               g_emu_mul_us / 1000.0, g_emu_add_us / 1000.0, g_emu_row_ms, g_emu_addj_ms, g_emu_zt_ms,
               g_emu_rr_ms, (unsigned)g_pace_us);

    if (const char* r = getenv("DES_RECORD"); r && *r && !start_record(r)) return 3;
    if (split_setup(dep)) while (!g_done && !g_halt) split_loop();

    // Keep answering: a peer may still be asking for a frame, or for FIN.
    uint32_t linger = env_u32("DES_LINGER_MS", 5000), t0 = des_millis();
    while (des_millis() - t0 < linger) split_loop();
    alarm(0);
    if (g_rec) fclose(g_rec);

    int code = g_halt ? (g_nkeys <= 1 && !g_keys_done ? 3 : 2) : (g_me == DES_PLANT && p_fail) ? 1 : 0;
    print_result(code);
    return code;
}
