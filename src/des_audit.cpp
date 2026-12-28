// =============================================================================
// des_audit.cpp — audit a supervisor node of a run of des_split
// =============================================================================
//
//   DES_AUDITOR_KEY_FILE=key des_audit TRANSCRIPT NODE SEED
//
// TRANSCRIPT is the plant's: every frame it sent and received, as on the wire
// (DES_RECORD of the plant; scripts/run.sh with DES_AUDIT=1). The opening of
// supervisor node NODE (the seed it printed in its summary, given to the
// auditor only) is checked against the commitment of its KEY, which also binds
// its tables. Then the auditor becomes that node: with the seed, the joint key
// and the session key with the plant, it feeds the engine of des_split, as node
// NODE, every frame the plant sent it, in the order of the transcript, and
// checks
//   (a) the computation: every row the node sent — the sum of its cells and of
//       an encryption of zero, and the node's part of its decryption — is the
//       one the seed and the events it was sent fix;
//   (b) the record: the chain of every step, recomputed from the event as the
//       plant sent it and the rows the node sent, is the one the node signed,
//       and the signature is valid.
// A difference in (a) is a deviation, which (b) makes undeniable; a message
// the transcript lacks is a gap, reported apart.
//
// The deployment (DES_PROBLEM's header, DES_FAMILY, DES_SUP_NODES, DES_NODE_MAP,
// DES_STEPS, DES_SEED) comes from the environment, as for the nodes, and the
// nodes' public keys from DES_PUBS_FILE. The auditor needs no private key: the
// session key with the plant follows from the node's share, which the seed
// gives, and the plant's public share, in its KEY; the key of the events, from
// the node's ephemeral key, which the seed also gives.
//
// The fresh randomness that the node mixes into its encryptions of zero before
// every step (cr_fresh) is redone from T_k, in the record of step k, with the
// auditor's own private key (DES_AUDITOR_KEY_FILE).
//
// Exit status: 0 = every step checked, no deviation; 1 = a deviation;
//              2 = no deviation, but gaps; 3 = the recording or the opening
//              cannot be used.
// =============================================================================

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <map>
#include <string>
#include <tuple>
#include <vector>

#ifndef DES_DATA_HEADER
#define DES_DATA_HEADER "supervisor_data_cluster_tool_2.h"
#endif

#include "des_split.h"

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
static std::vector<std::string> g_pubs;
static const char* des_id_priv() { return ""; }   // the auditor holds no node's private key
static const char* des_auditor_pub() { return ""; }  // it draws no fresh randomness: it redoes the node's
static const char* des_id_pub(int node) { return node < (int)g_pubs.size() ? g_pubs[node].c_str() : ""; }

static uint32_t env_u32(const char* name, uint32_t dflt) {
    const char* v = getenv(name);
    return (v && *v) ? (uint32_t)strtoul(v, nullptr, 10) : dflt;
}

static const char REC_MAGIC[8] = {'D', 'S', 'P', 'N', 'R', 'E', 'C', '1'};   // as des_container_main.cpp writes it

// ── check ───────────────────────────────────────────────────────────────────
struct Rec { uint64_t t; Frame f; };
static std::vector<Rec> g_rec;

static bool load(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "cannot read %s: %s\n", path, strerror(errno)); return false; }
    char m[8];
    if (fread(m, 1, 8, f) != 8 || memcmp(m, REC_MAGIC, 8)) { fprintf(stderr, "%s is not a recording\n", path); fclose(f); return false; }
    Rec r;
    while (fread(&r.t, 8, 1, f) == 1 && fread(r.f.b, 1, DES_FRAME_BYTES, f) == DES_FRAME_BYTES) g_rec.push_back(r);
    fclose(f);
    return true;
}

// The replayed node talks to the recording instead of the network: a frame of
// the plant is handed over only when the node waits for one, as on the network.
static std::vector<const Frame*> g_feed;
static size_t g_feed_i = 0;
static bool   g_feed_ok = false;
static std::vector<Frame> g_out;
static bool fake_begin() { return true; }
static bool fake_send(const void* fr, int len) { Frame x; memcpy(x.b, fr, len); g_out.push_back(x); return true; }
static bool fake_poll(void* fr, int len) {
    if (!g_feed_ok || g_feed_i >= g_feed.size()) return false;
    memcpy(fr, g_feed[g_feed_i++]->b, len);
    g_feed_ok = false;
    return true;
}
static void fake_service() { }

// The step from which the replay is worthless: the recording lacks its T_k.
static uint32_t g_blind_from = 0xffffffffu;
// A frame of the node to the plant, decrypted with the key of that direction.
static bool open_from_node(const Frame& f, Frame& out) {
    out = f;
    uint8_t iv[12]; gcm_nonce(out.b, iv);
    return mbedtls_gcm_auth_decrypt(&g_gcm[DES_PLANT][1], SPLIT_PAYLOAD, iv, sizeof(iv), out.b, sizeof(SplitHdr),
                                    out.b + DES_FRAME_BYTES - DES_TAG_BYTES, DES_TAG_BYTES, out.p(), out.p()) == 0;
}
static size_t item_bytes(const SplitHdr* h) {
    switch (h->type) {
    case T_DECS:  return DECS_ITEM;
    case T_SIGN:  return 32;                 // the record; the signature is checked apart
    default:      return 0;
    }
}
// The node's fresh randomness of step k, redone: x of a T_k, with the auditor's key a.
static mbedtls_mpi g_aud;
static int redo_fresh(uint32_t k, uint8_t T[PT_RAW], uint8_t x[SC_BYTES]) {
    memset(T, 0, PT_RAW); memset(x, 0, SC_BYTES);
    Frame p;
    for (const Rec& r : g_rec) {
        const SplitHdr* h = r.f.h();
        if (h->type != T_SIGN || h->seq != k || h->src != g_me || h->dst != DES_PLANT || h->cfg != g_cfg ||
            h->epoch != g_epochs[g_me] || !open_from_node(r.f, p)) continue;
        memcpy(T, p.p() + SIGN_T, PT_RAW);
        mbedtls_ecp_point P, S; mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&S);
        uint8_t s[PT_RAW] = {0};
        int ret = pt_from_raw(T, &P);
        if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, &P);
        if (ret == 0) ret = mbedtls_ecp_mul(&g_grp, &S, &g_aud, &P, mbedtls_ctr_drbg_random, &g_drbg);
        if (ret == 0) ret = pt_to_raw(&S, s);
        if (ret) printf("[audit] node %d, step %u: its T is no point of the curve\n", g_me, (unsigned)k);  // its rows will differ
        else memcpy(x, s, SC_BYTES);
        mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&S);
        return 0;
    }
    if (k < g_blind_from) g_blind_from = k;
    return 0;
}
typedef std::tuple<int, uint32_t, int> Key;  // type, step, frame
static Key key_of(const SplitHdr* h) { int t = h->type; uint32_t k = h->seq; int c = h->chunk; return Key(t, k, c); }
static const char* type_name(int t) {
    return t == T_DECS ? "row (sum and part of its decryption)" : t == T_SIGN ? "signed record" : "?";
}

static int check(const char* path, int j, const char* seed_hex) {
    DesDeploy dep; memset(&dep, 0, sizeof(dep));
    dep.node = j;
    dep.sup_nodes = (int)env_u32("DES_SUP_NODES", 1);
    const char* fam = getenv("DES_FAMILY");
    dep.family = !fam || !*fam || !strcmp(fam, "LMOD") ? DES_FAMILY_LMOD : !strcmp(fam, "MONO") ? DES_FAMILY_MONO :
                 !strcmp(fam, "LOC") ? DES_FAMILY_LOC : DES_FAMILY_LMOD_RED;
    dep.steps = env_u32("DES_STEPS", 0);
    dep.pool_steps = env_u32("DES_POOL_STEPS", 0);
    dep.rerand = env_u32("DES_RERAND", 0) != 0;
    dep.constwork = env_u32("DES_CONSTWORK", 0) != 0;
    dep.changed_rows = env_u32("DES_CHANGED_ROWS", 0) != 0;
    dep.local_events = env_u32("DES_LOCAL_EVENTS", 1) != 0;
    dep.sign_every = env_u32("DES_SIGN_EVERY", 10);
    dep.plants_in_nodes = env_u32("DES_PLANTS_IN_NODES", 0) != 0;
    dep.unctrl_ms = env_u32("DES_UNCTRL_MS", 0);
    dep.seed = env_u32("DES_SEED", 1);
    if (const char* m = getenv("DES_NODE_MAP"); m && *m) {
        const char* p = m;
        for (int i = 0; *p && i < DES_MAX_FACTORS; ++i) {
            while (*p == ',' || *p == ' ' || *p == '{' || *p == '}') ++p;
            if (!*p) break;
            dep.factor_node[i] = (uint8_t)strtoul(p, (char**)&p, 10);
        }
    }
    uint8_t seed[32];
    if (hex_in(seed_hex, seed, 32)) { fprintf(stderr, "the seed must be 64 hex digits\n"); return 3; }
    if (!load(path)) return 3;
    {
        const char* pf = getenv("DES_PUBS_FILE");
        FILE* f = fopen(pf ? pf : "/run/secrets/pubs", "r");
        if (!f) { fprintf(stderr, "cannot read the public keys (DES_PUBS_FILE)\n"); return 3; }
        char buf[512];
        while (fgets(buf, sizeof(buf), f)) {
            std::string s(buf);
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ')) s.pop_back();
            if (!s.empty() && s[0] != '#' && s.compare(0, 8, "auditor ")) g_pubs.push_back(s);
        }
        fclose(f);
    }

    // The node's tables and the deployment, as the node built them.
    g_dep = dep; g_me = j; NN = dep.sup_nodes + 1;
    if (j < 1 || j >= NN || !build_tables()) { fprintf(stderr, "bad deployment\n"); return 3; }
    g_cfg = config_fingerprint();
    cr_init("des_split_audit");
    {
        const char* kf = getenv("DES_AUDITOR_KEY_FILE");
        FILE* f = fopen(kf ? kf : "/run/secrets/auditor", "r");
        char buf[256] = ""; uint8_t a[SC_BYTES];
        bool ok = f && fgets(buf, sizeof(buf), f);
        if (f) fclose(f);
        buf[strcspn(buf, "\r\n ")] = 0;
        mbedtls_mpi_init(&g_aud);
        if (!ok || hex_in(buf, a, SC_BYTES) || mbedtls_mpi_read_binary(&g_aud, a, SC_BYTES) || mbedtls_ecp_check_privkey(&g_grp, &g_aud)) {
            fprintf(stderr, "cannot read the auditor's private key (DES_AUDITOR_KEY_FILE)\n"); return 3;
        }
        g_fresh = redo_fresh;
    }
    for (int i = 0; i < NN; ++i) {
        uint8_t b[PT_RAW];
        if (hex_in(des_id_pub(i), b, PT_RAW) || pt_from_raw(b, &g_idpub[i])) { fprintf(stderr, "bad public key of node %d\n", i); return 3; }
    }
    // Every node's KEY, the first of its epoch, signed with its identity key.
    uint8_t keys[DES_MAX_NODES][KEY_PAY]; bool have[DES_MAX_NODES] = {false};
    for (const Rec& r : g_rec) {
        const SplitHdr* h = r.f.h();
        if (h->type != T_KEY || h->cfg != g_cfg || h->src >= NN) continue;
        if (have[h->src] && h->epoch != g_epochs[h->src]) {
            printf("[audit] node %d restarted during the recording: only its first boot is checked\n", h->src);
            continue;
        }
        if (have[h->src] || !key_signed(r.f)) continue;
        memcpy(keys[h->src], r.f.p(), KEY_PAY); g_epochs[h->src] = h->epoch; have[h->src] = true;
    }
    for (int i = 0; i < NN; ++i)
        if (!have[i]) { printf("[audit] the recording lacks the KEY of node %d (configuration %08x)\n", i, (unsigned)g_cfg); return 3; }

    // Node j as it booted, but with its opened seed.
    g_pace_us = 0;
    DES_TRANSPORT_IMPL.begin = fake_begin; DES_TRANSPORT_IMPL.send = fake_send;
    DES_TRANSPORT_IMPL.poll = fake_poll; DES_TRANSPORT_IMPL.service = fake_service;
    sup_setup();                                        // draws a seed of its own: replaced
    memcpy(s_seed, seed, 32);
    {
        std::vector<uint8_t> t = tables_bytes();
        std::vector<uint8_t> m((const uint8_t*)"des_split commit", (const uint8_t*)"des_split commit" + 16);
        m.push_back((uint8_t)j);
        m.insert(m.end(), seed, seed + 32);
        m.insert(m.end(), t.begin(), t.end());
        uint8_t c[32]; cr_sha256(m.data(), m.size(), c);
        if (memcmp(c, keys[j] + KEY_MSG, 32)) {
            printf("[audit] DEVIATION node %d: the seed and the tables do not open the commitment of its KEY\n", j);
            return 1;
        }
    }
    uint8_t mine[KEY_MSG], eph[PT_RAW];
    if (cr_keygen(s_seed, mine) || memcmp(mine, keys[j], PT_RAW)) {
        printf("[audit] DEVIATION node %d: its share is not the one the seed gives\n", j);
        return 1;
    }
    if (cr_ephemeral(s_seed, eph) || memcmp(eph, keys[j] + KEY_MSG + 32, PT_RAW)) {
        printf("[audit] DEVIATION node %d: its ephemeral key is not the one the seed gives\n", j);
        return 1;
    }
    for (int i = 0; i < NN; ++i) {
        memcpy(g_keys[i], keys[i], KEY_PAY); g_have_key[i] = true;
        if (i != j && cr_check_share(i, g_keys[i])) { printf("[audit] the share of node %d fails its proof\n", i); return 3; }
    }
    g_nkeys = NN; g_epoch = g_epochs[j];
    printf("[audit] node %d: the seed opens its commitment and gives its share; replaying it\n", j);
    keys_complete();                                    // the keys, the session, the initial state

    // The plant's frames to node j, in the order of the recording.
    for (const Rec& r : g_rec) {
        const SplitHdr* h = r.f.h();
        if (h->src == DES_PLANT && h->dst == j && h->type != T_KEY && h->cfg == g_cfg && h->epoch == g_epochs[0]) g_feed.push_back(&r.f);
    }
    bool idle = false;
    for (uint32_t quiet = 0; !g_halt && !g_done && quiet < 50; ) {
        g_feed_ok = idle;
        int got = drain();
        bool w = sup_loop();
        idle = !got && !w;
        quiet = idle && g_feed_i >= g_feed.size() ? quiet + 1 : 0;
    }
    if (g_halt) { printf("[audit] the replay halted: %s\n", g_halt_why); return 3; }

    // What the node should have sent (the replay), what it sent, and what
    // the plant sent it (the recording), every frame decrypted.
    std::map<Key, Frame> want, got, plant;
    for (const Frame& f : g_out) {
        Frame p;
        if (f.h()->type != T_SIGN && item_bytes(f.h()) && open_from_node(f, p)) want.emplace(key_of(p.h()), p);
    }
    for (const Rec& r : g_rec) {
        const SplitHdr* h = r.f.h();
        if (h->cfg != g_cfg || h->type == T_KEY) continue;
        Frame p;
        if (h->src == j && h->dst == DES_PLANT && h->epoch == g_epochs[j] && item_bytes(h)) {
            if (open_from_node(r.f, p)) got.emplace(key_of(p.h()), p);
            else printf("[audit] a frame of node %d fails authentication: not from the run\n", j);
        } else if (h->src == DES_PLANT && h->dst == j && h->epoch == g_epochs[0] && h->type == T_STEP) {
            p = r.f;
            if (cr_open(DES_PLANT, p.b, sizeof(SplitHdr), p.p(), SPLIT_PAYLOAD, p.b + DES_FRAME_BYTES - DES_TAG_BYTES) == 0)
                plant.emplace(key_of(p.h()), p);
        }
    }
    std::map<uint32_t, int> bad, gap;
    uint32_t last = 0;
    // (a) The computation: every row.
    for (auto& kv : want) {
        int type; uint32_t k; int c; std::tie(type, k, c) = kv.first;
        last = std::max(last, k);
        auto it = got.find(kv.first);
        if (it == got.end() || k >= g_blind_from) { ++gap[k]; continue; }
        const Frame& a = kv.second; const Frame& b = it->second;
        if (a.h()->count != b.h()->count || memcmp(a.p(), b.p(), item_bytes(a.h())) != 0) {
            ++bad[k]; printf("DEVIATION node %d, step %u: %s, frame %d\n", j, (unsigned)k, type_name(type), c);
        }
    }
    // A message beyond the last step the replay reached is unverified, not a
    // deviation: the transcript lacks a frame the node needed.
    uint32_t reached = last;
    for (auto& kv : got) last = std::max(last, std::get<1>(kv.first));
    if (reached < last) printf("[audit] node %d: the replay stopped after step %u of %u: the transcript lacks a frame it needed\n",
                               j, (unsigned)reached, (unsigned)last);
    for (auto& kv : got)
        if (std::get<0>(kv.first) != T_SIGN && !want.count(kv.first)) {
            int type; uint32_t k; int c; std::tie(type, k, c) = kv.first;
            if (k > reached) { ++gap[k]; continue; }
            ++bad[k]; printf("DEVIATION node %d, step %u: %s, frame %d, which it should not have sent\n", j, (unsigned)k, type_name(type), c);
        }
    // (b) The record: the chain of every step, from the messages the node
    // exchanged with the plant as the recording has them, against the record
    // the node signed; a step whose messages the recording lacks goes on from
    // the signed record.
    uint32_t signed_ok = 0;
    chain_start(j);
    for (uint32_t k = 0; k <= last; ++k) {
        Hashes hd;
        bool whole = true;
        uint16_t x = (uint16_t)EV_BOOT;
        if (k > 0) {
            auto st = plant.find(Key(T_STEP, k, 0));
            if (st == plant.end()) whole = false; else memcpy(&x, st->second.p(), 2);
        }
        auto first = got.lower_bound(Key(T_DECS, k, 0));
        if (first != got.end() && std::get<0>(first->first) == T_DECS && std::get<1>(first->first) == k) {
            int n = first->second.h()->nchunks;
            hd.assign((size_t)32 * n, 0);
            for (int c = 0; c < n; ++c) {
                auto it = got.find(Key(T_DECS, k, c));
                if (it == got.end()) { whole = false; continue; }
                cr_sha256(it->second.p(), DECS_ITEM, &hd[(size_t)32 * c]);
            }
        }
        auto sg = got.find(Key(T_SIGN, k, 0));
        if (sg == got.end()) { ++gap[k]; continue; }
        const uint8_t* rec = sg->second.p();
        uint8_t m[53]; signed_msg(j, k, rec, m);
        bool has_sig = false;
        for (int i = 0; i < SIG_BYTES; ++i) has_sig |= rec[32 + i] != 0;
        if (has_sig && cr_verify(j, m, sizeof(m), rec + 32)) { ++bad[k]; printf("DEVIATION node %d, step %u: a bad signature of its record\n", j, (unsigned)k); }
        if (!has_sig && sign_due(k)) { ++bad[k]; printf("DEVIATION node %d, step %u: an unsigned record it had to sign\n", j, (unsigned)k); }
        if (!whole) { ++gap[k]; memcpy(g_chain[j], rec, 32); continue; }
        chain_step(j, k, x, hd, rec + SIGN_T);
        if (memcmp(g_chain[j], rec, 32) != 0) {
            ++bad[k]; printf("DEVIATION node %d, step %u: it signed a record of messages it did not exchange\n", j, (unsigned)k);
            memcpy(g_chain[j], rec, 32);
        } else ++signed_ok;
    }
    uint32_t whole = 0;
    for (uint32_t k = 0; k <= last; ++k) whole += !bad.count(k) && !gap.count(k);
    size_t nbad = 0, ngap = 0;
    for (auto& kv : bad) nbad += kv.second;
    for (auto& kv : gap) ngap += kv.second;
    printf("[audit-result] node %d: steps %u (the boot included), checked entirely %u, records signed and matching %u, "
           "deviations %zu, gaps %zu; %zu frames of the plant replayed\n",
           j, (unsigned)(last + 1), (unsigned)whole, (unsigned)signed_ok, nbad, ngap, g_feed_i);
    if (nbad) printf("[audit] node %d DEVIATED from the protocol, and signed it\n", j);
    else printf("[audit] node %d followed the protocol%s\n", j, ngap ? " in every frame the recording has" : "");
    return nbad ? 1 : ngap ? 2 : 0;
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IOLBF, 0);
    (void)split_setup; (void)split_loop;               // the nodes' entry points: not the auditor's
    if (argc >= 4) return check(argv[1], atoi(argv[2]), argv[3]);
    fprintf(stderr, "usage: des_audit TRANSCRIPT NODE SEED\n");
    return 3;
}
