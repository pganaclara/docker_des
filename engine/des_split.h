// =============================================================================
// des_split.h — the plant and the supervisors on N nodes (protocol 10)
// =============================================================================
//
// One node is the PLANT: it observes the events, fires a controllable event
// only if the supervisors allow it, and finishes the decryption of the
// decisions. The other nodes are SUPERVISOR NODES: each holds the tables and
// the encrypted state of one or more FACTORS, the supervisors whose
// conjunction controls the plant: the monolithic supervisor alone, the local
// modular supervisors, their reduced versions, or — the point of this version
// — the LOCALIZED local modular supervisors made by UltraDES
// (tools/ultrades/localize.py): one small controller per local modular
// supervisor and per component of the plant (agent), deployed with that
// component and deciding its controllable events.
//
// This is the two-board protocol of PHE-SCT (github.com/lacsed/PHE-SCT,
// des_split/, up to commit 8214c5b) with one supervisor board per node:
//
//   * every supervisor node j and the plant split the key of j's cells:
//     Y_j = (k_0 + k_j) G. Neither decrypts a cell alone, and the supervisor
//     nodes together cannot decrypt anything without the plant;
//   * the plant sends the event to each node, encrypted under a key of its
//     own that moves on at every step (a hash ratchet from an ephemeral key,
//     protocol 8 of PHE-SCT); with local events a node is told only the events
//     of its own alphabet, and "none" otherwise;
//   * at the event the cells MOVE (protocol 9): each event is a permutation of
//     the cells when it is injective, as completed in struct Moves; a
//     converging event, as in the localized controllers, adds the cells it
//     merges and fills the states left over with fresh encryptions of zero;
//   * each controllable event has its own row per factor that decides it: the
//     sum of the cells of the states that allow it, plus a fresh Enc(0), and
//     the node's part D = -k_j U of its decryption; the plant tests it with
//     its share as it arrives (one row per frame);
//   * the encryptions of zero are drawn ahead, as a STOCK (the first steps at
//     boot), and topped up between events, so that a run has no end;
//   * a lost row is asked for again after twice the gap at which rows come.
//
// Three options address the limitations of the two-board version:
//   rerand       every cell gets a fresh Enc(0) at every step: two reads of a
//                node's memory share no ciphertext, so they cannot be matched;
//   constwork    a node does the same point additions whatever the event;
//   local events a node learns only the events of its own controllers.
//
// One step k, after the plant fired σ (every supervisor node j in parallel):
//
//   plant (share k_0)                          supervisor node j (share k_j)
//     STEP(k, σ or "none", encrypted) ────▶    the cells of its factors move;
//                                              re-randomized; then, row by
//                                              row: Σ allowing cells ⊞ Enc(0),
//                                              D = -k_j U
//     ◀─────────────────────────── DECS(k) × its rows
//   V + D - k_0 U of each row as it
//   arrives → decisions
//     ◀─────────────────────────── SIGN(k): the record of the step
//     ◀─────────────────────────── READY(k+1): its stock for the next step
//
// Every frame but KEY is encrypted and authenticated with AES-256-GCM under a
// session key of the plant and the node it goes to; KEY, which carries only
// public values, is signed with the node's identity key. Every frame is 1400
// bytes.
//
// The nodes are assumed to follow the protocol and to learn what they can from
// what they see (honest-but-curious). Each supervisor node is accountable: it
// commits at boot to its tables and to a seed from which it draws all its
// randomness, and signs after every step a chain of SHA-256 over the event as
// it came and the rows it sent, which the plant checks; an auditor given the
// seed redoes every step from the plant's transcript (src/des_audit.cpp).
//
// The plant node also runs the reference supervisors in clear, as an oracle
// that checks every decision; a deployment would omit it.
// =============================================================================

#pragma once

#define MBEDTLS_ALLOW_PRIVATE_ACCESS   // the comb table of Y, in set_grpY()

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>

// ── platform ─────────────────────────────────────────────────────────────────
#if defined(ARDUINO)
#  include <Arduino.h>
#  include <esp_timer.h>
#  ifndef DES_LOG
#    define DES_LOG(...) Serial.printf(__VA_ARGS__)
#  endif
#  define DES_YIELD() yield()
static uint32_t des_millis()              { return (uint32_t)millis(); }
static uint64_t des_micros()              { return (uint64_t)esp_timer_get_time(); }
static void     des_sleep_ms(uint32_t ms) { delay(ms); }
static void     des_pace()                { delay(1); }   // the receiver's mailbox is small
#else
#  include <time.h>
#  include <sched.h>
#  ifndef DES_LOG
#    define DES_LOG(...) printf(__VA_ARGS__)
#  endif
#  define DES_YIELD() sched_yield()
#  ifndef PROGMEM
#    define PROGMEM
#  endif
#  ifndef pgm_read_byte
#    define pgm_read_byte(a) (*(const uint8_t*)(a))
#  endif
#  ifndef pgm_read_word
#    define pgm_read_word(a) (*(const uint16_t*)(a))
#  endif
#  ifndef pgm_read_ptr
#    define pgm_read_ptr(a)  (*(void* const*)(a))
#  endif
#  ifndef strncpy_P
#    define strncpy_P strncpy
#  endif
static uint64_t des_micros() {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000ULL + ts.tv_nsec / 1000ULL;
}
static uint32_t des_millis() { return (uint32_t)(des_micros() / 1000ULL); }
static void des_sleep_us(uint32_t us) {
    struct timespec ts; ts.tv_sec = us / 1000000; ts.tv_nsec = (long)(us % 1000000) * 1000L;
    nanosleep(&ts, nullptr);
}
static void des_sleep_ms(uint32_t ms) { des_sleep_us(ms * 1000u); }
// A socket buffer holds about 150 frames: a burst of more is spread out
// (the platform may change the pause; the ESP32 pauses 1 ms).
static uint32_t g_pace_us = 200;
static void des_pace() { des_sleep_us(g_pace_us); }
// Nothing to do and nothing received: give the CPU away for a moment.
static void des_idle() { des_sleep_us(100); }
#endif
#if defined(ARDUINO)
static void des_idle() { }
#endif

#include DES_DATA_HEADER
static_assert(EVENT_COUNT <= 64, "the alphabets use a 64-bit event mask");
#ifdef DES_LOC_HEADER                 // the localized controllers (tools/ultrades/localize.py)
#  include DES_LOC_HEADER
#  define HAS_LOC 1
#else
#  define HAS_LOC 0
#endif

#ifndef DES_MCAST_PORT
#define DES_MCAST_PORT 5079         // not des_distributed's 5077 nor the two boards' 5078
#endif
#ifndef DES_FRAME_BYTES
#define DES_FRAME_BYTES 1400        // one UDP datagram, below the Ethernet MTU
#endif
#include "des_transport.h"

#define DES_MAX_NODES   17          // the plant and up to 16 supervisor nodes
#define DES_MAX_FACTORS 32
#define DES_PLANT       0
#define DES_FAMILY_MONO     0       // the monolithic supervisor
#define DES_FAMILY_LMOD     1       // the local modular supervisors, which embed the local plants
#define DES_FAMILY_LMOD_RED 2       // the same, reduced
#define DES_FAMILY_LOC      3       // the localized local modular supervisors (UltraDES), one per supervisor and agent

// The deployment: the same on every node but `node`.
struct DesDeploy {
    int      node;                   // 0: the plant; 1 .. sup_nodes: a supervisor node
    int      sup_nodes;              // M
    int      family;                 // DES_FAMILY_*
    uint8_t  factor_node[DES_MAX_FACTORS];  // the node of each factor; all 0: contiguous blocks
    uint32_t steps;                  // 0: the trace of the header; else the planner, so many steps
    uint32_t seed;                   // the planner's
    uint32_t pool_steps;             // steps whose encryptions of zero are kept ahead (0: the whole run; 1 step with rerand)
    bool     rerand;                 // every cell re-randomized at every step
    bool     constwork;              // the same work at every step, whatever the event
    bool     changed_rows;           // only the rows of the controllers the event moved
    bool     local_events;           // a node is told only the events of its own alphabet
    uint32_t sign_every;             // a node signs its record every so many steps (and at boot and at the end)
    bool     plants_in_nodes;        // LOC: each plant component, encrypted, on the node of its controllers
    uint32_t unctrl_ms;              // > 0: the plant node fires the controllable events; an uncontrollable
                                     // event happens this many ms after the step that made it possible
                                     // (the operation of the machine, a timer); 0: as soon as it is chosen
};

// The identity keys (hex), from the platform: this node's private key, and
// the public key of every node. A node holds no other private key.
static const char* des_id_priv();
static const char* des_id_pub(int node);
// The auditor's public key A (hex), from the platform. Its private key is on
// no node: only the auditor can redo the fresh randomness of a run (cr_fresh).
static const char* des_auditor_pub();

// Set while the node computes a step (from the event to the decisions), and
// clear between events; a platform may time or emulate the step's operations.
static volatile bool g_in_step = false;
// Set by a thread while it does work that the boards do between events and
// that the platform should also time or emulate: signing and checking a step's record.
static thread_local bool t_emu = false;
// Percentage of the received frames dropped on purpose, to test the resends
// (the platform sets it; 0 in a deployment).
static int g_loss_pct = 0;
// The platform may charge each operation of a step what it costs on a board
// (des_container_main.cpp emulates the ESP32-S3): t0 is when the operation
// began; the scalar multiplications are charged apart. Unset: nothing.
enum { EMU_ROW = 1, EMU_ZT, EMU_MERGE, EMU_RR };
static void (*g_emu)(int what, int n, uint64_t t0) = nullptr;
#define EMU(w, n, t0) do { if (g_emu && g_in_step) g_emu((w), (n), (t0)); } while (0)

// =============================================================================
// 1. Cells and the crypto they need
// =============================================================================
//
// The curve is NIST P-192, P-224 or P-256 (DES_CURVE). A point travels raw,
// x || y (all zero = the point at infinity), and is refused when read if it
// is not on the curve; a cell (a ciphertext (U, V)) is two points.

#ifndef DES_CURVE
#define DES_CURVE 256
#endif
#if DES_CURVE != 192 && DES_CURVE != 224 && DES_CURVE != 256
#  error "DES_CURVE must be 192, 224 or 256 (NIST P-192, P-224, P-256)"
#endif
#define SC_BYTES  (DES_CURVE / 8)                   // a coordinate, a scalar mod N
#define PT_RAW    (2 * SC_BYTES)
#define CELL_RAW  (2 * PT_RAW)
#define SIG_BYTES (PT_RAW + SC_BYTES)               // a Schnorr signature or proof: R, z
#define KEY_MSG   (PT_RAW + SIG_BYTES)              // Y_i, then the proof that k_i is known
#define DES_TAG_BYTES 16

#include <mbedtls/ecp.h>
#include <mbedtls/bignum.h>
#include <mbedtls/entropy.h>
#include <mbedtls/platform_util.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/md.h>
#include <mbedtls/gcm.h>

#if DES_CURVE == 192
#  define DES_ECP_ID MBEDTLS_ECP_DP_SECP192R1
#elif DES_CURVE == 224
#  define DES_ECP_ID MBEDTLS_ECP_DP_SECP224R1
#else
#  define DES_ECP_ID MBEDTLS_ECP_DP_SECP256R1
#endif

#define CR_FN static __attribute__((unused))       // each role uses only some of them

static int                      g_me = 0;            // this node
static mbedtls_ecp_group        g_grp, g_grpY;       // the curve; the same with Y as its generator
static mbedtls_ecp_point        g_Y;                 // the key of this node's cells: (k_0 + k_me) G
static mbedtls_ecp_point        g_Yi[DES_MAX_NODES]; // every node's share k_i G
static mbedtls_ecp_point        g_idpub[DES_MAX_NODES];  // every node's identity key
static mbedtls_mpi              g_one, g_neg_k, g_id; // 1; N - k_me, this node's share; its identity key
static mbedtls_mpi              g_neg_e;             // N - e_me: a supervisor node's ephemeral key, until the event key is made
static uint8_t                  g_evk[DES_MAX_NODES][32];  // the event key with each peer, moved on at every step
static mbedtls_gcm_context      g_gcm[DES_MAX_NODES][2];  // with each peer: [0] plant → supervisor, [1] back
static mbedtls_ctr_drbg_context g_drbg;
static mbedtls_entropy_context  g_entropy;
static uint8_t                  g_dummy[CELL_RAW];   // (G, G), for constant work

static inline void swap_pt(mbedtls_ecp_point* a, mbedtls_ecp_point* b) {
    mbedtls_ecp_point t = *a; *a = *b; *b = t;
}
static bool pt_raw_is_inf(const uint8_t* p) {
    uint8_t acc = 0;
    for (int i = 0; i < PT_RAW; ++i) acc |= p[i];
    return acc == 0;
}
static int pt_from_raw(const uint8_t raw[PT_RAW], mbedtls_ecp_point* P) {
    if (pt_raw_is_inf(raw)) return mbedtls_ecp_set_zero(P);
    uint8_t b[1 + PT_RAW]; b[0] = 0x04; memcpy(b + 1, raw, PT_RAW);
    int ret = mbedtls_ecp_point_read_binary(&g_grp, P, b, sizeof(b));
    if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, P);  // on the curve
    return ret;
}
static int pt_to_raw(mbedtls_ecp_point* P, uint8_t raw[PT_RAW]) {
    if (mbedtls_ecp_is_zero(P)) { memset(raw, 0, PT_RAW); return 0; }
    uint8_t b[1 + PT_RAW]; size_t len = 0;
    int ret = mbedtls_ecp_point_write_binary(&g_grp, P, MBEDTLS_ECP_PF_UNCOMPRESSED,
                                             &len, b, sizeof(b));
    if (ret == 0) memcpy(raw, b + 1, PT_RAW);
    return ret;
}
// R = A + B. mbedtls_ecp_muladd refuses the point at infinity as an input.
static int pt_add(mbedtls_ecp_point* R, mbedtls_ecp_point* A, mbedtls_ecp_point* B) {
    if (mbedtls_ecp_is_zero(A)) return mbedtls_ecp_copy(R, B);
    if (mbedtls_ecp_is_zero(B)) return mbedtls_ecp_copy(R, A);
    return mbedtls_ecp_muladd(&g_grp, R, &g_one, A, &g_one, B);
}
static int pt_neg(mbedtls_ecp_point* P) {                  // P = -P: (x, p - y)
    if (mbedtls_ecp_is_zero(P)) return 0;
    return mbedtls_mpi_sub_mpi(&P->Y, &g_grp.P, &P->Y);
}
// (U, V) = (sG, sY), the encryption of zero with the random number s. Both
// are fixed-base multiplications: Y has its own precomputed table (g_grpY).
static int enc_with(mbedtls_mpi* s, mbedtls_ecp_point* U, mbedtls_ecp_point* V) {
    int ret = mbedtls_ecp_mul(&g_grp, U, s, &g_grp.G, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = mbedtls_ecp_mul(&g_grpY, V, s, &g_grpY.G, mbedtls_ctr_drbg_random, &g_drbg);
    return ret;
}
static int enc0(mbedtls_ecp_point* U, mbedtls_ecp_point* V) {
    mbedtls_mpi s; mbedtls_mpi_init(&s);
    int ret = mbedtls_ecp_gen_privkey(&g_grp, &s, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = enc_with(&s, U, V);
    mbedtls_mpi_free(&s);
    return ret;
}
// HMAC-SHA256(seed, tag || a || b || ctr): randomness derived from a seed.
static void det_bytes(const uint8_t seed[32], const char* tag, uint32_t a, uint32_t b, uint8_t ctr,
                      uint8_t out[32]) {
    uint8_t m[32];
    size_t n = strlen(tag);                                 // a few letters
    memcpy(m, tag, n); memcpy(m + n, &a, 4); memcpy(m + n + 4, &b, 4); m[n + 8] = ctr;
    mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), seed, 32, m, n + 9, out);
}
// s = (det_bytes(.., 1) || det_bytes(.., 2)) mod (N - 1) + 1, in 1 .. N - 1.
static int det_scalar(const uint8_t seed[32], const char* tag, uint32_t a, uint32_t b, mbedtls_mpi* s) {
    uint8_t h[64];
    det_bytes(seed, tag, a, b, 1, h); det_bytes(seed, tag, a, b, 2, h + 32);
    mbedtls_mpi x, n1, r; mbedtls_mpi_init(&x); mbedtls_mpi_init(&n1); mbedtls_mpi_init(&r);
    int ret = mbedtls_mpi_read_binary(&x, h, sizeof(h));
    if (ret == 0) ret = mbedtls_mpi_sub_mpi(&n1, &g_grp.N, &g_one);
    if (ret == 0) ret = mbedtls_mpi_mod_mpi(&r, &x, &n1);
    if (ret == 0) ret = mbedtls_mpi_add_mpi(s, &r, &g_one);
    memset(h, 0, sizeof(h));
    mbedtls_mpi_free(&x); mbedtls_mpi_free(&n1); mbedtls_mpi_free(&r);
    return ret;
}
// W = (N - k_me) U = -k_me U, the point at infinity if U is. The scalar
// multiplication is blinded (a DRBG callback), against timing and power analysis.
static int neg_share_times(mbedtls_ecp_point* U, mbedtls_ecp_point* W) {
    if (mbedtls_ecp_is_zero(U)) return mbedtls_ecp_set_zero(W);
    return mbedtls_ecp_mul(&g_grp, W, &g_neg_k, U, mbedtls_ctr_drbg_random, &g_drbg);
}
// Schnorr with the key x over the bytes pre: R = tG for a random t,
// c = SHA-256(pre || R) mod N, z = t + c x mod N; sig = R || z. It holds iff
// zG - cX = R.
static int schnorr_c(const uint8_t* pre, size_t n, const uint8_t R[PT_RAW], mbedtls_mpi* c) {
    std::vector<uint8_t> m(pre, pre + n);
    m.insert(m.end(), R, R + PT_RAW);
    uint8_t h[32];
    mbedtls_mpi x; mbedtls_mpi_init(&x);
    int ret = mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), m.data(), m.size(), h);
    if (ret == 0) ret = mbedtls_mpi_read_binary(&x, h, sizeof(h));
    if (ret == 0) ret = mbedtls_mpi_mod_mpi(c, &x, &g_grp.N);
    mbedtls_mpi_free(&x);
    return ret;
}
static int schnorr_sign(const mbedtls_mpi* x, const uint8_t* pre, size_t n, uint8_t sig[SIG_BYTES]) {
    mbedtls_mpi t, c, cx, z;
    mbedtls_mpi_init(&t); mbedtls_mpi_init(&c); mbedtls_mpi_init(&cx); mbedtls_mpi_init(&z);
    mbedtls_ecp_point R; mbedtls_ecp_point_init(&R);
    int ret = mbedtls_ecp_gen_keypair(&g_grp, &t, &R, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = pt_to_raw(&R, sig);
    if (ret == 0) ret = schnorr_c(pre, n, sig, &c);
    if (ret == 0) ret = mbedtls_mpi_mul_mpi(&cx, &c, x);
    if (ret == 0) ret = mbedtls_mpi_add_mpi(&z, &cx, &t);
    if (ret == 0) ret = mbedtls_mpi_mod_mpi(&cx, &z, &g_grp.N);
    if (ret == 0) ret = mbedtls_mpi_write_binary(&cx, sig + PT_RAW, SC_BYTES);
    mbedtls_mpi_free(&t); mbedtls_mpi_free(&c); mbedtls_mpi_free(&cx); mbedtls_mpi_free(&z);
    mbedtls_ecp_point_free(&R);
    return ret;
}
static int schnorr_check(mbedtls_ecp_point* X, const uint8_t* pre, size_t n, const uint8_t sig[SIG_BYTES]) {
    mbedtls_ecp_point R, T; mbedtls_ecp_point_init(&R); mbedtls_ecp_point_init(&T);
    mbedtls_mpi c, nc, z; mbedtls_mpi_init(&c); mbedtls_mpi_init(&nc); mbedtls_mpi_init(&z);
    int ret = pt_from_raw(sig, &R);
    if (ret == 0) ret = mbedtls_mpi_read_binary(&z, sig + PT_RAW, SC_BYTES);
    if (ret == 0) ret = schnorr_c(pre, n, sig, &c);
    if (ret == 0) ret = mbedtls_mpi_sub_mpi(&nc, &g_grp.N, &c);
    if (ret == 0) ret = mbedtls_ecp_muladd(&g_grp, &T, &z, &g_grp.G, &nc, X);
    if (ret == 0 && mbedtls_ecp_point_cmp(&T, &R) != 0) ret = -1;
    mbedtls_ecp_point_free(&R); mbedtls_ecp_point_free(&T);
    mbedtls_mpi_free(&c); mbedtls_mpi_free(&nc); mbedtls_mpi_free(&z);
    return ret;
}
static int hex_in(const char* hex, uint8_t* out, size_t n) {
    if (!hex || strlen(hex) != 2 * n) return -1;
    for (size_t i = 0; i < n; ++i) {
        unsigned v = 0;
        if (sscanf(hex + 2 * i, "%2x", &v) != 1) return -1;
        out[i] = (uint8_t)v;
    }
    return 0;
}

CR_FN void cr_init(const char* pers) {
    mbedtls_ecp_group_init(&g_grp); mbedtls_ecp_group_init(&g_grpY); mbedtls_ecp_point_init(&g_Y);
    mbedtls_mpi_init(&g_one); mbedtls_mpi_init(&g_neg_k); mbedtls_mpi_init(&g_id); mbedtls_mpi_init(&g_neg_e);
    for (int i = 0; i < DES_MAX_NODES; ++i) { mbedtls_ecp_point_init(&g_Yi[i]); mbedtls_ecp_point_init(&g_idpub[i]); }
    mbedtls_ctr_drbg_init(&g_drbg); mbedtls_entropy_init(&g_entropy);
    mbedtls_mpi_lset(&g_one, 1);
    mbedtls_ctr_drbg_seed(&g_drbg, mbedtls_entropy_func, &g_entropy,
                          (const uint8_t*)pers, strlen(pers));
    mbedtls_ecp_group_load(&g_grp, DES_ECP_ID);
    pt_to_raw(&g_grp.G, g_dummy);
    memcpy(g_dummy + PT_RAW, g_dummy, PT_RAW);
}
CR_FN uint32_t cr_random32() {
    uint32_t r = 0;
    mbedtls_ctr_drbg_random(&g_drbg, (unsigned char*)&r, sizeof(r));
    return r;
}
// This node's identity key and every node's public key; fails unless this
// node's public key is its private key's.
CR_FN int cr_identity(int nodes) {
    uint8_t b[PT_RAW];
    mbedtls_ecp_point Q; mbedtls_ecp_point_init(&Q);
    int ret = hex_in(des_id_priv(), b, SC_BYTES);
    if (ret == 0) ret = mbedtls_mpi_read_binary(&g_id, b, SC_BYTES);
    if (ret == 0) ret = mbedtls_ecp_check_privkey(&g_grp, &g_id);
    if (ret == 0) ret = mbedtls_ecp_mul(&g_grp, &Q, &g_id, &g_grp.G, mbedtls_ctr_drbg_random, &g_drbg);
    for (int i = 0; i < nodes && ret == 0; ++i) {
        ret = hex_in(des_id_pub(i), b, PT_RAW);
        if (ret == 0) ret = pt_from_raw(b, &g_idpub[i]);
        if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, &g_idpub[i]);   // not the point at infinity
    }
    if (ret == 0 && mbedtls_ecp_point_cmp(&Q, &g_idpub[g_me]) != 0) ret = -1;
    memset(b, 0, sizeof(b));
    mbedtls_ecp_point_free(&Q);
    return ret;
}
CR_FN int cr_sign(const uint8_t* msg, size_t len, uint8_t sig[SIG_BYTES]) {
    return schnorr_sign(&g_id, msg, len, sig);
}
CR_FN int cr_verify(int node, const uint8_t* msg, size_t len, const uint8_t sig[SIG_BYTES]) {
    return schnorr_check(&g_idpub[node], msg, len, sig);
}
// This node's share k_me: msg = Y_me = k_me G and a proof that the node knows
// k_me (a Schnorr signature of node || Y_me under k_me). Without the proof, the
// last node to publish could send aG minus the others' shares, and the joint
// key would be aG: it alone would hold the whole key. The node's number in the
// proof keeps it from being passed off as another node's. k_me is random, or
// derived from seed (a supervisor node's, for the audit).
CR_FN int cr_keygen(const uint8_t* seed, uint8_t msg[KEY_MSG]) {
    mbedtls_mpi k; mbedtls_mpi_init(&k);
    uint8_t pre[1 + PT_RAW];
    int ret = seed ? det_scalar(seed, "share", 0, 0, &k)
                   : mbedtls_ecp_gen_privkey(&g_grp, &k, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = mbedtls_ecp_mul(&g_grp, &g_Yi[g_me], &k, &g_grp.G, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = mbedtls_mpi_sub_mpi(&g_neg_k, &g_grp.N, &k);
    if (ret == 0) ret = pt_to_raw(&g_Yi[g_me], msg);
    pre[0] = (uint8_t)g_me; memcpy(pre + 1, msg, PT_RAW);
    if (ret == 0) ret = schnorr_sign(&k, pre, sizeof(pre), msg + PT_RAW);
    mbedtls_mpi_free(&k);                               // only N - k_me is kept
    return ret;
}
CR_FN int cr_check_share(int node, const uint8_t msg[KEY_MSG]) {
    uint8_t pre[1 + PT_RAW];
    pre[0] = (uint8_t)node; memcpy(pre + 1, msg, PT_RAW);
    int ret = pt_from_raw(msg, &g_Yi[node]);
    if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, &g_Yi[node]);   // not the point at infinity
    if (ret == 0) ret = schnorr_check(&g_Yi[node], pre, sizeof(pre), msg + PT_RAW);
    return ret;
}
// g_grpY: the curve with g_Y as its generator, so that the multiplications by
// Y keep a precomputed comb table, as those by G do (sY costs about half).
static int set_grpY() {
    mbedtls_ecp_group_free(&g_grpY); mbedtls_ecp_group_init(&g_grpY);
    int ret = mbedtls_ecp_group_load(&g_grpY, DES_ECP_ID);
    if (ret == 0) {
        mbedtls_ecp_point_init(&g_grpY.G);          // the static generator is dropped, not freed
        ret = mbedtls_ecp_copy(&g_grpY.G, &g_Y);
        g_grpY.T = nullptr; g_grpY.T_size = 0;      // G's table is not Y's: made at the first use
    }
    return ret;
}
// The key of a supervisor node's cells: Y = Y_0 + Y_j, the plant's share and
// the node's. Only the plant and node j together can decrypt them: no other
// node, and not every supervisor node together without the plant.
CR_FN int cr_pair(int j) {
    int ret = pt_add(&g_Y, &g_Yi[DES_PLANT], &g_Yi[j]);
    if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, &g_Y);        // not the point at infinity
    if (ret == 0) ret = set_grpY();
    return ret;
}
// A supervisor node's ephemeral key e_j, from its seed: E_j = e_j G goes in
// its KEY; N - e_j is kept only until the event key is made (cr_event_key).
CR_FN int cr_ephemeral(const uint8_t seed[32], uint8_t E[PT_RAW]) {
    mbedtls_mpi e; mbedtls_mpi_init(&e);
    mbedtls_ecp_point P; mbedtls_ecp_point_init(&P);
    int ret = det_scalar(seed, "event", 0, 0, &e);
    if (ret == 0) ret = mbedtls_ecp_mul(&g_grp, &P, &e, &g_grp.G, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = pt_to_raw(&P, E);
    if (ret == 0) ret = mbedtls_mpi_sub_mpi(&g_neg_e, &g_grp.N, &e);
    mbedtls_mpi_free(&e);
    mbedtls_ecp_point_free(&P);
    return ret;
}
// The first key K_1 of the events between the plant and node j: HMAC-SHA256
// of the x of e_j k_0 G — the plant computes it as -k_0 E_j, the node as
// -e_j Y_0 and then erases e_j — and of the digest of every node's KEY. It is
// not derived from k_j, which stays in the node's memory all the run: whoever
// reads that memory cannot make K_1 again and decrypt the events it recorded.
CR_FN int cr_event_key(int peer, const uint8_t E_raw[PT_RAW], const uint8_t digest[32]) {
    mbedtls_ecp_point X, E; mbedtls_ecp_point_init(&X); mbedtls_ecp_point_init(&E);
    uint8_t x[PT_RAW];
    int ret = 0;
    if (g_me == DES_PLANT) {
        ret = pt_from_raw(E_raw, &E);
        if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, &E);       // not the point at infinity
        if (ret == 0) ret = neg_share_times(&E, &X);
    } else {
        ret = mbedtls_ecp_mul(&g_grp, &X, &g_neg_e, &g_Yi[DES_PLANT], mbedtls_ctr_drbg_random, &g_drbg);
        mbedtls_mpi_free(&g_neg_e); mbedtls_mpi_init(&g_neg_e);          // e_j erased
    }
    if (ret == 0) ret = pt_to_raw(&X, x);
    uint8_t m[15 + 32 + 1];
    memcpy(m, "des_split event", 15); memcpy(m + 15, digest, 32); m[47] = (uint8_t)(g_me == DES_PLANT ? peer : g_me);
    if (ret == 0) ret = mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), x, SC_BYTES, m, sizeof(m), g_evk[peer]);
    memset(x, 0, sizeof(x));
    mbedtls_ecp_point_free(&X); mbedtls_ecp_point_free(&E);
    return ret;
}
// out = HMAC-SHA256(key, label): the event's keystream ("event") and the next
// key ("next"), a hash ratchet: an earlier key cannot be made from a later one.
CR_FN void cr_kdf(const uint8_t key[32], const char* label, uint8_t out[32]) {
    uint8_t h[32];
    mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), key, 32, (const uint8_t*)label, strlen(label), h);
    memcpy(out, h, 32);
    memset(h, 0, sizeof(h));
}
CR_FN void cr_ratchet(uint8_t key[32]) { cr_kdf(key, "next", key); }

// Fresh randomness that a read of this node's memory cannot foresee and that
// the auditor can redo: t from the operating system's entropy (not from g_drbg,
// whose state is in the memory read), T = tG, made public in the record of the
// step, and x = the x of tA, A being the auditor's key. t is erased at once.
CR_FN int cr_fresh(uint8_t T[PT_RAW], uint8_t x[SC_BYTES]) {
    uint8_t h[64], a[PT_RAW];
    mbedtls_mpi v, n1, t; mbedtls_mpi_init(&v); mbedtls_mpi_init(&n1); mbedtls_mpi_init(&t);
    mbedtls_ecp_point P, A; mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&A);
    int ret = mbedtls_entropy_func(&g_entropy, h, 32);
    if (ret == 0) ret = mbedtls_entropy_func(&g_entropy, h + 32, 32);
    if (ret == 0) ret = mbedtls_mpi_read_binary(&v, h, sizeof(h));
    if (ret == 0) ret = mbedtls_mpi_sub_mpi(&n1, &g_grp.N, &g_one);
    if (ret == 0) ret = mbedtls_mpi_mod_mpi(&t, &v, &n1);
    if (ret == 0) ret = mbedtls_mpi_add_mpi(&t, &t, &g_one);              // 1 .. N - 1
    if (ret == 0) ret = hex_in(des_auditor_pub(), a, PT_RAW);
    if (ret == 0) ret = pt_from_raw(a, &A);
    if (ret == 0) ret = mbedtls_ecp_check_pubkey(&g_grp, &A);             // not the point at infinity
    if (ret == 0) ret = mbedtls_ecp_mul(&g_grp, &P, &t, &g_grp.G, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = pt_to_raw(&P, T);
    if (ret == 0) ret = mbedtls_ecp_mul(&g_grp, &P, &t, &A, mbedtls_ctr_drbg_random, &g_drbg);
    if (ret == 0) ret = pt_to_raw(&P, a);
    if (ret == 0) memcpy(x, a, SC_BYTES);
    mbedtls_platform_zeroize(h, sizeof(h)); mbedtls_platform_zeroize(a, sizeof(a));
    mbedtls_mpi_free(&v); mbedtls_mpi_free(&n1); mbedtls_mpi_free(&t);
    mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&A);
    return ret;
}
// z = HMAC-SHA256(z, "des_split fresh" || k || T || x).
CR_FN void cr_mix(uint8_t z[32], uint32_t k, const uint8_t T[PT_RAW], const uint8_t x[SC_BYTES]) {
    uint8_t m[15 + 4 + PT_RAW + SC_BYTES], h[32];
    memcpy(m, "des_split fresh", 15); memcpy(m + 15, &k, 4);
    memcpy(m + 19, T, PT_RAW); memcpy(m + 19 + PT_RAW, x, SC_BYTES);
    mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), z, 32, m, sizeof(m), h);
    memcpy(z, h, 32);
    mbedtls_platform_zeroize(h, sizeof(h)); mbedtls_platform_zeroize(m, sizeof(m));
}

// The session keys with a peer, one per direction: HMAC-SHA256 of the x of
// the Diffie–Hellman k_me k_peer G of the two shares (only the two nodes can
// compute it) and of the digest of every node's KEY, so that two nodes that
// saw different keys cannot talk. Each is an AES-256-GCM key.
CR_FN int cr_session(int peer, const uint8_t digest[32]) {
    mbedtls_ecp_point W; mbedtls_ecp_point_init(&W);
    uint8_t w[PT_RAW], key[32];
    int ret = neg_share_times(&g_Yi[peer], &W);        // -k_me k_peer G: the same x on both nodes
    if (ret == 0) ret = pt_to_raw(&W, w);
    for (int d = 0; d < 2 && ret == 0; ++d) {
        uint8_t m[13 + 1 + 32];
        memcpy(m, "des_split gcm", 13); m[13] = (uint8_t)(d + 1); memcpy(m + 14, digest, 32);
        ret = mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), w, SC_BYTES, m, sizeof(m), key);
        if (ret == 0) {
            mbedtls_gcm_init(&g_gcm[peer][d]);
            ret = mbedtls_gcm_setkey(&g_gcm[peer][d], MBEDTLS_CIPHER_ID_AES, key, 256);
        }
    }
    memset(w, 0, sizeof(w)); memset(key, 0, sizeof(key));
    mbedtls_ecp_point_free(&W);
    return ret;
}
// A frame's payload encrypted in place and its tag, with the header as
// associated data (authenticated, not encrypted), or checked and decrypted.
// The nonce is the sender's epoch, its frame counter and the two nodes, never
// twice the same under a key.
static void gcm_nonce(const uint8_t* hdr, uint8_t iv[12]);
CR_FN int cr_seal(int peer, uint8_t* hdr, size_t hlen, uint8_t* pay, size_t plen, uint8_t tag[DES_TAG_BYTES]) {
    uint8_t iv[12]; gcm_nonce(hdr, iv);
    int d = g_me == DES_PLANT ? 0 : 1;                 // 0: from the plant
    return mbedtls_gcm_crypt_and_tag(&g_gcm[peer][d], MBEDTLS_GCM_ENCRYPT, plen, iv, sizeof(iv), hdr, hlen,
                                     pay, pay, DES_TAG_BYTES, tag);
}
CR_FN int cr_open(int peer, const uint8_t* hdr, size_t hlen, uint8_t* pay, size_t plen, const uint8_t tag[DES_TAG_BYTES]) {
    uint8_t iv[12]; gcm_nonce(hdr, iv);
    int d = g_me == DES_PLANT ? 1 : 0;
    return mbedtls_gcm_auth_decrypt(&g_gcm[peer][d], plen, iv, sizeof(iv), hdr, hlen, tag, DES_TAG_BYTES, pay, pay);
}
CR_FN int cr_enc(int m, uint8_t cell[CELL_RAW]) {               // a fresh encryption of m
    mbedtls_ecp_point U, V, W;
    mbedtls_ecp_point_init(&U); mbedtls_ecp_point_init(&V); mbedtls_ecp_point_init(&W);
    int ret = enc0(&U, &V);
    if (ret == 0 && m) { ret = pt_add(&W, &V, &g_grp.G); if (ret == 0) swap_pt(&V, &W); }
    if (ret == 0) ret = pt_to_raw(&U, cell);
    if (ret == 0) ret = pt_to_raw(&V, cell + PT_RAW);
    mbedtls_ecp_point_free(&U); mbedtls_ecp_point_free(&V); mbedtls_ecp_point_free(&W);
    return ret;
}
// The same with the random number derived from a secret seed, so that an
// auditor given the seed can redo it (det_scalar).
CR_FN int cr_enc_det(int m, const uint8_t seed[32], const char* tag, uint32_t a, uint32_t b,
                     uint8_t cell[CELL_RAW]) {
    mbedtls_mpi s; mbedtls_mpi_init(&s);
    mbedtls_ecp_point U, V, W;
    mbedtls_ecp_point_init(&U); mbedtls_ecp_point_init(&V); mbedtls_ecp_point_init(&W);
    int ret = det_scalar(seed, tag, a, b, &s);
    if (ret == 0) ret = enc_with(&s, &U, &V);
    if (ret == 0 && m) { ret = pt_add(&W, &V, &g_grp.G); if (ret == 0) swap_pt(&V, &W); }
    if (ret == 0) ret = pt_to_raw(&U, cell);
    if (ret == 0) ret = pt_to_raw(&V, cell + PT_RAW);
    mbedtls_mpi_free(&s);
    mbedtls_ecp_point_free(&U); mbedtls_ecp_point_free(&V); mbedtls_ecp_point_free(&W);
    return ret;
}
// out = s·cell, both points, with s derived from the seed: the cell's message
// times s, a uniform nonzero scalar the receiver does not know.
CR_FN int cr_blind_det(const uint8_t cell[CELL_RAW], const uint8_t seed[32], const char* tag,
                       uint32_t a, uint32_t b, uint8_t out[CELL_RAW]) {
    mbedtls_mpi s; mbedtls_mpi_init(&s);
    mbedtls_ecp_point P, R; mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&R);
    int ret = det_scalar(seed, tag, a, b, &s);
    for (int h = 0; h < 2 && ret == 0; ++h) {
        ret = pt_from_raw(cell + h * PT_RAW, &P);
        if (ret == 0) ret = mbedtls_ecp_is_zero(&P) ? mbedtls_ecp_set_zero(&R)
                          : mbedtls_ecp_mul(&g_grp, &R, &s, &P, mbedtls_ctr_drbg_random, &g_drbg);
        if (ret == 0) ret = pt_to_raw(&R, out + h * PT_RAW);
    }
    mbedtls_mpi_free(&s);
    mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&R);
    return ret;
}
CR_FN uint32_t cr_det_u32(const uint8_t seed[32], const char* tag, uint32_t a, uint32_t b) {
    uint8_t h[32];
    det_bytes(seed, tag, a, b, 1, h);
    uint32_t v; memcpy(&v, h, 4);
    return v;
}
CR_FN void cr_sha256(const uint8_t* m, size_t n, uint8_t out[32]) {
    mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), m, n, out);
}
CR_FN void cr_random_bytes(uint8_t* out, size_t n) {
    mbedtls_ctr_drbg_random(&g_drbg, out, n);
}
// out = the sum of cnt cells, or out = a - b (sub).
static int cell_combine(const uint8_t* const* cells, int cnt, bool sub, uint8_t out[CELL_RAW]) {
    mbedtls_ecp_point S[2], P, T;
    mbedtls_ecp_point_init(&S[0]); mbedtls_ecp_point_init(&S[1]);
    mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&T);
    int ret = mbedtls_ecp_set_zero(&S[0]);
    if (ret == 0) ret = mbedtls_ecp_set_zero(&S[1]);
    for (int i = 0; i < cnt && ret == 0; ++i) {
        for (int h = 0; h < 2 && ret == 0; ++h) {
            ret = pt_from_raw(cells[i] + h * PT_RAW, &P);
            if (ret == 0 && sub && i > 0) ret = pt_neg(&P);
            if (ret == 0) ret = pt_add(&T, &S[h], &P);
            if (ret == 0) swap_pt(&S[h], &T);
        }
    }
    if (ret == 0) ret = pt_to_raw(&S[0], out);
    if (ret == 0) ret = pt_to_raw(&S[1], out + PT_RAW);
    mbedtls_ecp_point_free(&S[0]); mbedtls_ecp_point_free(&S[1]);
    mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&T);
    return ret;
}
// A supervisor node keeps, with every cell (U, V) and every encryption of zero
// of its stock, the point W = -k_j U, its part of the decryption, made when the
// cell is made. As D is linear in U, the D of a row is then the sum of the W of
// its cells: the step needs no scalar multiplication. W adds nothing a reader
// of the node's memory could not compute: k_j and U are there too.
#define CW (CELL_RAW + PT_RAW)
// out = the sum of the points at ptrs[i] + off (cnt of them).
static int pts_sum(const uint8_t* const* ptrs, int cnt, size_t off, uint8_t out[PT_RAW]) {
    mbedtls_ecp_point S, P, T;
    mbedtls_ecp_point_init(&S); mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&T);
    int ret = mbedtls_ecp_set_zero(&S);
    for (int i = 0; i < cnt && ret == 0; ++i) {
        ret = pt_from_raw(ptrs[i] + off, &P);
        if (ret == 0) ret = pt_add(&T, &S, &P);
        if (ret == 0) swap_pt(&S, &T);
    }
    if (ret == 0) ret = pt_to_raw(&S, out);
    mbedtls_ecp_point_free(&S); mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&T);
    return ret;
}
CR_FN int cr_sum(const uint8_t* const* cells, int cnt, uint8_t out[CELL_RAW]) {
    return cell_combine(cells, cnt, false, out);
}
CR_FN int cr_add_into(uint8_t acc[CELL_RAW], const uint8_t cell[CELL_RAW]) {   // acc ⊞= cell
    const uint8_t* two[2] = {acc, cell};
    return cell_combine(two, 2, false, acc);
}
CR_FN int cr_sub(const uint8_t a[CELL_RAW], const uint8_t b[CELL_RAW], uint8_t out[CELL_RAW]) {
    const uint8_t* two[2] = {a, b};
    return cell_combine(two, 2, true, out);
}
// out = cell ⊞ z, z a fresh encryption of zero, or out = z when cell is null;
// the same work either way.
CR_FN int cr_rerandomize(const uint8_t* cell, const uint8_t z[CELL_RAW], uint8_t out[CELL_RAW]) {
    mbedtls_ecp_point Z, C, T;
    mbedtls_ecp_point_init(&Z); mbedtls_ecp_point_init(&C); mbedtls_ecp_point_init(&T);
    // An empty cell takes the dummy (G, G) through the same reading and
    // addition, and the result is thrown away: the time does not show which
    // cells were empty, which would hint at the event.
    const uint8_t* in = cell ? cell : g_dummy;
    int ret = 0;
    for (int h = 0; h < 2 && ret == 0; ++h) {
        ret = pt_from_raw(z + h * PT_RAW, &Z);
        if (ret == 0) ret = pt_from_raw(in + h * PT_RAW, &C);
        if (ret == 0) ret = pt_add(&T, &C, &Z);
        if (ret == 0) ret = pt_to_raw(cell ? &T : &Z, out + h * PT_RAW);
    }
    mbedtls_ecp_point_free(&Z); mbedtls_ecp_point_free(&C); mbedtls_ecp_point_free(&T);
    return ret;
}
// D = -k_me U, this node's part of the decryption of a cell whose U is given.
CR_FN int cr_partial(const uint8_t U_raw[PT_RAW], uint8_t D[PT_RAW]) {
    mbedtls_ecp_point U, W;
    mbedtls_ecp_point_init(&U); mbedtls_ecp_point_init(&W);
    int ret = pt_from_raw(U_raw, &U);
    if (ret == 0) ret = neg_share_times(&U, &W);
    if (ret == 0) ret = pt_to_raw(&W, D);
    mbedtls_ecp_point_free(&U); mbedtls_ecp_point_free(&W);
    return ret;
}
// V + Σ D_i - k_me U, which is mG with the parts D_i of every other node:
// 0 if m = 0, 1 if not, or < 0 on error.
CR_FN int cr_zero_test(const uint8_t cell[CELL_RAW], const uint8_t* D, int nD) {
    mbedtls_ecp_point U, R, P, T;
    mbedtls_ecp_point_init(&U); mbedtls_ecp_point_init(&R);
    mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&T);
    int ret = pt_from_raw(cell, &U);
    if (ret == 0) ret = pt_from_raw(cell + PT_RAW, &R);
    for (int i = 0; i < nD && ret == 0; ++i) {
        ret = pt_from_raw(D + (size_t)i * PT_RAW, &P);
        if (ret == 0) ret = pt_add(&T, &R, &P);
        if (ret == 0) swap_pt(&R, &T);
    }
    if (ret == 0) ret = neg_share_times(&U, &P);
    if (ret == 0) ret = pt_add(&T, &R, &P);
    int bit = (ret == 0) ? (mbedtls_ecp_is_zero(&T) ? 0 : 1) : ret;
    mbedtls_ecp_point_free(&U); mbedtls_ecp_point_free(&R);
    mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&T);
    return bit;
}
// Self-test of the share and the zero test, under the share alone (Y = Y_me,
// no other part); cr_pair replaces Y afterwards.
CR_FN bool cr_self_test() {
    uint8_t c0[CELL_RAW], c1[CELL_RAW];
    return mbedtls_ecp_copy(&g_Y, &g_Yi[g_me]) == 0 && set_grpY() == 0 &&
           cr_enc(0, c0) == 0 && cr_enc(1, c1) == 0 &&
           cr_zero_test(c0, nullptr, 0) == 0 && cr_zero_test(c1, nullptr, 0) == 1;
}

// =============================================================================
// 2. The factors and their tables
// =============================================================================

struct Factor {
    const SupDesc* d;
    int n;                          // states
    int node;                       // the supervisor node that holds it
    int off;                        // its first cell among its node's cells
    uint64_t alpha;                 // its alphabet: the events with transitions
    std::vector<int> toff;          // offset of e's pairs in trans
    int decides;                    // LOC: the one event it decides; -1: every event it disables; -2: a set; -3: a plant (every event it has)
    uint64_t dmask;                 // the events it decides (decides != -1)
    int agent;                      // LOC: the component it is deployed with; -1: none
    char name[16];
};
static std::vector<Factor> g_F;     // the factors the supervisor nodes hold
static std::vector<Factor> g_Fref;  // the plant's reference supervisors, in clear (the oracle)
static std::vector<Factor> g_Fpl;   // the plant's components (LOC header), to know what it can do
static DesDeploy g_dep;
static int       NN = 0;            // nodes: the plant and the supervisor nodes
static uint64_t  g_ctrl = 0;        // bit e: e is controllable

static inline int8_t   pm_i8 (const int8_t*   a, int i) { return (int8_t) pgm_read_byte(a + i); }
static inline int16_t  pm_i16(const int16_t*  a, int i) { return (int16_t)pgm_read_word(a + i); }
static inline uint16_t pm_u16(const uint16_t* a, int i) { return (uint16_t)pgm_read_word(a + i); }
static int  tcnt(const Factor& f, int e)          { return pm_u16(f.d->tcnt, e); }
static int  tfrom(const Factor& f, int e, int p)  { return pm_i16(f.d->trans, (f.toff[e] + p) * 2); }
static int  tto(const Factor& f, int e, int p)    { return pm_i16(f.d->trans, (f.toff[e] + p) * 2 + 1); }
static bool enabled(const Factor& f, int e, int q) { return pm_i8(f.d->enable, e * f.n + q) != 0; }
static int  initial(const Factor& f) {
    for (int q = 0; q < f.n; ++q) if (pm_i8(f.d->init, q)) return q;
    return 0;
}
static int  step_of(const Factor& f, int e, int q) {          // -1: e is not defined in q
    for (int p = 0; p < tcnt(f, e); ++p) if (tfrom(f, e, p) == q) return tto(f, e, p);
    return -1;
}
static bool in_alpha(const Factor& f, int e) { return (f.alpha >> e) & 1; }

static const char* ev_name(int e, char* buf) {
    strncpy_P(buf, (const char*)pgm_read_ptr(&EVENT_NAMES[e]), 15);
    buf[15] = 0; return buf;
}
// 'a…' controllable, 'b…' not, otherwise an odd trailing digit is
// controllable (FMS, cluster tool, small factory).
static bool derive_controllable(int e) {
#ifdef DES_CONTROLLABLE_MASK
    return ((uint64_t)(DES_CONTROLLABLE_MASK) >> e) & 1u;
#else
    char nm[16]; ev_name(e, nm);
    if (nm[0] == 'a') return true;
    if (nm[0] == 'b') return false;
    int last = -1;
    for (int i = 0; nm[i]; ++i) if (nm[i] >= '0' && nm[i] <= '9') last = nm[i] - '0';
    return last >= 0 ? (last & 1) != 0 : true;
#endif
}
static const char* family_name(int fam) {
    return fam == DES_FAMILY_MONO ? "MONO" : fam == DES_FAMILY_LMOD ? "LMOD" : fam == DES_FAMILY_LOC ? "LOC" : "LMOD_RED";
}

static Factor make_factor(const SupDesc* d) {
    Factor f; f.d = d; f.n = d->num_states; f.node = 0; f.off = 0; f.alpha = 0; f.decides = -1; f.dmask = 0; f.agent = -1;
    f.toff.assign(EVENT_COUNT, 0);
    int off = 0;
    for (int e = 0; e < EVENT_COUNT; ++e) { f.toff[e] = off; off += pm_u16(d->tcnt, e); }
    for (int e = 0; e < EVENT_COUNT; ++e) if (pm_u16(d->tcnt, e)) f.alpha |= 1ULL << e;
    strncpy_P(f.name, (const char*)d->name, 15); f.name[15] = 0;
    return f;
}
static bool load_factors(int family, std::vector<Factor>& out) {
    out.clear();
    if (family == DES_FAMILY_MONO) {
#if HAS_MONO
        out.push_back(make_factor(&MONO_SUP));
#endif
    } else if (family == DES_FAMILY_LMOD) {
        for (int i = 0; i < LMOD_COUNT; ++i) out.push_back(make_factor(&LMOD_SUPS[i]));
    } else if (family == DES_FAMILY_LMOD_RED) {
        for (int i = 0; i < LMOD_RED_COUNT; ++i) out.push_back(make_factor(&LMOD_RED_SUPS[i]));
    } else {
#if HAS_LOC
        for (int i = 0; i < LOC_COUNT; ++i) {
            Factor f = make_factor(&LOC_SUPS[i]);
            f.agent = LOC_AGENT[i];
#if defined(LOC_MULTI)
            f.decides = -2; f.dmask = LOC_DECIDES[i];   // its agent's controllable events (UltraDES)
#else
            f.decides = LOC_EVENT[i]; f.dmask = 1ULL << f.decides;
#endif
            f.alpha |= f.dmask;                    // its events, even where they only loop
            out.push_back(f);
        }
#endif
    }
    return !out.empty() && out.size() <= DES_MAX_FACTORS;
}

// The new state of a factor for an event e of its alphabet: the cells MOVE.
// The cell of a state q' that e enters is the sum of the cells of the states
// e leads to q' (one cell when e is injective; a converging event, as in the
// localized controllers, adds them). A state that e neither leaves nor enters
// keeps its cell (a self-loop). A state that e leaves and does not enter gets
// the cell of a state that e enters and does not leave (the way back), both
// in the order of the states: in the closed loop e happens only at a state
// where it is defined, so these cells all encrypt 0. When e converges there
// are more states left than ways back, and each extra one gets a fresh
// encryption of zero from the stock (the DEFICIT of e). An injective e is a
// permutation of the cells. This is the rule of
// PHE-SCT's move_all, which drew the deficit during the step instead.
struct Moves {
    std::vector<uint16_t> to, src0, nsrc, src;   // states entered: their sources
    std::vector<uint16_t> orphan, donor;         // left and not entered, and their ways back
    int deficit = 0, adds = 0;                   // fresh Enc(0); point additions of the sums
};
static std::vector<Moves> g_moves;               // [f * EVENT_COUNT + e]

// A ROW is the decision of one event by one factor: the sum of the cells of
// the factor's states that allow it, plus a fresh Enc_Y(0), which encrypts 1
// iff the factor allows the event. A localized controller has one row, its
// event's; the other families one row per controllable event the factor
// disables somewhere. The plant allows a controllable event when every row of
// it decrypts to 1 (with the localized controllers there is one per event, so
// the plant learns the decision and nothing more).
struct Row { int f; int ev; std::vector<uint16_t> q; };
static std::vector<Row> g_rows;
static uint64_t g_free = 0;         // controllable events no factor ever disables

// Per node: its factors, its cells, its rows, its alphabet and its stock.
static std::vector<int>      g_node_factors[DES_MAX_NODES];
static int                   g_ncells[DES_MAX_NODES];
static std::vector<int>      g_node_rows[DES_MAX_NODES];
static uint64_t              g_node_alpha[DES_MAX_NODES];
static int                   g_node_deficit[DES_MAX_NODES];  // max over the events
static int                   g_node_adds[DES_MAX_NODES];     // max over the events (constant work)

static bool build_tables() {
    if (!load_factors(g_dep.family, g_F)) return false;
    g_Fref.clear(); g_Fpl.clear();
    if (g_dep.family == DES_FAMILY_LOC || g_dep.family == DES_FAMILY_LMOD_RED) {
        if (!load_factors(DES_FAMILY_LMOD, g_Fref)) return false;
    }
#if HAS_LOC
    for (int i = 0; i < PLANT_COUNT; ++i) g_Fpl.push_back(make_factor(&PLANT_SUPS[i]));
    // Plants in the nodes: each plant component becomes a factor of its own,
    // encrypted like the controllers, on the node of its agent (the controllers
    // deployed with it). Its rows say whether each of its events is possible;
    // with them the plant node needs no plant model to decide what can happen.
    if (g_dep.plants_in_nodes) {
        if (g_dep.family != DES_FAMILY_LOC) return false;
        int A = LOC_AGENT_COUNT;
        for (int i = 0; i < PLANT_COUNT; ++i) {
            Factor f = make_factor(&PLANT_SUPS[i]);
            f.decides = -3; f.dmask = f.alpha;
            f.agent = -1;
            for (int a = 0; a < LOC_AGENT_COUNT; ++a) if (strcmp(LOC_AGENT_NAMES[a], f.name) == 0) f.agent = a;
            if (f.agent < 0) f.agent = A++;              // a plant with no controller: a node of its own
            g_F.push_back(f);
        }
        if (g_F.size() > DES_MAX_FACTORS) return false;
    }
#else
    if (g_dep.plants_in_nodes) return false;
#endif
    for (int e = 0; e < EVENT_COUNT; ++e) if (derive_controllable(e)) g_ctrl |= 1ULL << e;
    int F = (int)g_F.size(), M = g_dep.sup_nodes;
    bool given = false;
    for (int f = 0; f < F; ++f) given |= g_dep.factor_node[f] != 0;
    int A = 0;                                    // agents (LOC)
    for (int f = 0; f < F; ++f) A = std::max(A, g_F[f].agent + 1);
    for (int f = 0; f < F; ++f) {
        if (given) g_F[f].node = g_dep.factor_node[f];
        else if (A > 0) g_F[f].node = 1 + g_F[f].agent * M / A;   // with its agent: blocks of agents
        else g_F[f].node = 1 + f * M / F;                          // contiguous blocks
        if (g_F[f].node < 1 || g_F[f].node > M) return false;
    }
    for (int j = 1; j <= M; ++j) {
        g_node_factors[j].clear(); g_ncells[j] = 0; g_node_alpha[j] = 0;
        for (int f = 0; f < F; ++f) if (g_F[f].node == j) {
            g_F[f].off = g_ncells[j]; g_ncells[j] += g_F[f].n;
            g_node_factors[j].push_back(f);
            g_node_alpha[j] |= g_F[f].alpha;
        }
        if (g_node_factors[j].empty()) return false;   // every node holds a factor
    }
    g_moves.assign((size_t)F * EVENT_COUNT, Moves());
    for (int f = 0; f < F; ++f) {
        const Factor& fa = g_F[f];
        for (int e = 0; e < EVENT_COUNT; ++e) {
            if (!in_alpha(fa, e)) continue;
            Moves& mv = g_moves[(size_t)f * EVENT_COUNT + e];
            std::vector<std::vector<uint16_t>> into(fa.n);
            std::vector<uint8_t> leaves(fa.n, 0);
            for (int p = 0; p < tcnt(fa, e); ++p) {
                into[tto(fa, e, p)].push_back((uint16_t)tfrom(fa, e, p));
                leaves[tfrom(fa, e, p)] = 1;
            }
            for (int q = 0; q < fa.n; ++q) {
                if (into[q].empty()) continue;
                mv.to.push_back((uint16_t)q); mv.src0.push_back((uint16_t)mv.src.size());
                mv.nsrc.push_back((uint16_t)into[q].size());
                for (uint16_t s : into[q]) mv.src.push_back(s);
                mv.adds += 2 * ((int)into[q].size() - 1);          // two points per cell
            }
            for (int q = 0; q < fa.n; ++q) {
                if (leaves[q] && into[q].empty()) mv.orphan.push_back((uint16_t)q);
                if (!leaves[q] && !into[q].empty()) mv.donor.push_back((uint16_t)q);
            }
            mv.deficit = (int)mv.orphan.size() - (int)mv.donor.size();
            if (mv.deficit < 0) return false;                       // cannot happen: |dom| >= |img|
        }
    }
    for (int f = 0; f < F; ++f) {
        const Factor& fa = g_F[f];
        for (int e = 0; e < EVENT_COUNT; ++e) {
            if (!in_alpha(fa, e)) continue;
            if (!((g_ctrl >> e) & 1) && fa.decides != -3) continue;    // only a plant says what can happen
            if (fa.decides != -1 && !((fa.dmask >> e) & 1)) continue;   // a controller decides only its own
            Row r; r.f = f; r.ev = e;
            bool any_off = false;
            for (int q = 0; q < fa.n; ++q) { if (enabled(fa, e, q)) r.q.push_back((uint16_t)q); else any_off = true; }
            if (!any_off && fa.decides < 0) continue;              // never disabled by this factor
            g_rows.push_back(r);
        }
    }
    for (int e = 0; e < EVENT_COUNT; ++e) {
        if (!((g_ctrl >> e) & 1)) continue;
        bool has = false;
        for (const Row& r : g_rows) has |= r.ev == e;
        if (!has) g_free |= 1ULL << e;
    }
    if (g_rows.empty() || g_rows.size() > 65000) return false;
    for (int j = 1; j <= M; ++j) {
        g_node_rows[j].clear();
        for (size_t r = 0; r < g_rows.size(); ++r) if (g_F[g_rows[r].f].node == j) g_node_rows[j].push_back((int)r);
        g_node_deficit[j] = 0; g_node_adds[j] = 0;
        for (int e = 0; e < EVENT_COUNT; ++e) {
            int d = 0, a = 0;
            for (int f : g_node_factors[j]) if (in_alpha(g_F[f], e)) {
                d += g_moves[(size_t)f * EVENT_COUNT + e].deficit;
                a += g_moves[(size_t)f * EVENT_COUNT + e].adds;
            }
            g_node_deficit[j] = std::max(g_node_deficit[j], d);
            g_node_adds[j] = std::max(g_node_adds[j], a);
        }
    }
    return true;
}
static int total_steps() { return g_dep.steps ? (int)g_dep.steps : SIM_SEQ_LEN; }
// The steps whose record a node signs: the boot, every sign_every steps, the last.
static bool sign_due(uint32_t k) {
    uint32_t K = g_dep.sign_every ? g_dep.sign_every : 1;
    return k == 0 || k % K == 0 || k == (uint32_t)total_steps();
}
// The rows node j sends at step k after event e (k = 0: the boot).
static void step_rows(int j, uint32_t k, int e, std::vector<int>& out) {
    out.clear();
    for (int r : g_node_rows[j])
        if (k == 0 || !g_dep.changed_rows || in_alpha(g_F[g_rows[r].f], e)) out.push_back(r);
}

// What every node must agree on: the protocol, the deployment, the tables, the trace.
static uint32_t g_cfg = 0;
static uint32_t config_fingerprint() {
    uint32_t h = 2166136261u;
    auto mix = [&](uint32_t v) { for (int i = 0; i < 4; ++i) { h ^= (v >> (8 * i)) & 0xff; h *= 16777619u; } };
    mix(0x5350u + 11);                              // protocol version 11
    mix(DES_CURVE); mix((uint32_t)NN); mix((uint32_t)g_dep.family);
    mix(g_dep.steps); mix(g_dep.seed);
    mix(g_dep.rerand); mix(g_dep.constwork); mix(g_dep.changed_rows); mix(g_dep.local_events); mix(g_dep.sign_every); mix(g_dep.plants_in_nodes);
    mix(EVENT_COUNT); mix((uint32_t)g_ctrl); mix((uint32_t)(g_ctrl >> 32));
    for (const Factor& f : g_F) {
        mix((uint32_t)f.n); mix((uint32_t)f.node); mix((uint32_t)f.decides);
        mix((uint32_t)f.dmask); mix((uint32_t)(f.dmask >> 32));
        for (int q = 0; q < f.n; ++q) mix(pm_i8(f.d->init, q));
        for (int e = 0; e < EVENT_COUNT; ++e) {
            mix(tcnt(f, e));
            for (int p = 0; p < tcnt(f, e); ++p) { mix(tfrom(f, e, p)); mix(tto(f, e, p)); }
            for (int q = 0; q < f.n; ++q) mix(enabled(f, e, q));
        }
    }
    for (int i = 0; i < SIM_SEQ_LEN; ++i) mix(pm_u16(SIM_SEQ, i));
    return h;
}

// =============================================================================
// 3. Frames
// =============================================================================

enum : uint8_t { T_KEY = 1, T_READY, T_STEP, T_DECS, T_NACK, T_FIN, T_SIGN };
#define EV_NONE   0xFFFEu                          // "an event outside your alphabet"
#define EV_BOOT   0xFFFFu                          // the event of the boot "step"

struct __attribute__((packed)) SplitHdr {
    uint32_t magic;      // 'DSPN'
    uint8_t  type;
    uint8_t  src;        // sender's node
    uint8_t  dst;        // receiver's node; 0xFF: every node (KEY)
    uint8_t  rsv;
    uint16_t chunk;      // this frame's index within its message
    uint16_t nchunks;    // frames in the message
    uint16_t count;      // items in this frame
    uint32_t epoch;      // sender's, random per boot
    uint32_t peer;       // receiver's epoch as the sender knows it (0: KEY)
    uint32_t cfg;        // configuration fingerprint
    uint32_t seq;        // step (0 = boot)
    uint32_t ctr;        // the sender's frame counter: with its epoch, the nonce
};
#define SPLIT_MAGIC   0x4E505344u
#define DST_ALL       0xFF
#define SPLIT_PAYLOAD (DES_FRAME_BYTES - (int)sizeof(SplitHdr) - DES_TAG_BYTES)
#define DECS_ITEM     (2 + CELL_RAW + PT_RAW)      // row, sum, D = -k_j U: one per frame
#define KEY_PAY       (KEY_MSG + 32 + PT_RAW)      // share, proof, the node's commitment, E_j
#define SIGN_T        (32 + SIG_BYTES)             // where T_k is in SIGN
#define SIGN_PAY      (SIGN_T + PT_RAW)            // h_k, the node's signature of it, T_k (cr_fresh)
static_assert(KEY_PAY + SIG_BYTES <= SPLIT_PAYLOAD + DES_TAG_BYTES, "KEY does not fit a frame");

struct Frame {
    uint8_t b[DES_FRAME_BYTES];
    SplitHdr*       h()       { return (SplitHdr*)b; }
    const SplitHdr* h() const { return (const SplitHdr*)b; }
    uint8_t*        p()       { return b + sizeof(SplitHdr); }
    const uint8_t*  p() const { return b + sizeof(SplitHdr); }
};

static uint32_t g_epoch = 0, g_epochs[DES_MAX_NODES];
static uint8_t  g_keys[DES_MAX_NODES][KEY_PAY];   // every node's KEY payload
static bool     g_have_key[DES_MAX_NODES];
static int      g_nkeys = 0;
static bool     g_keys_done = false;
static bool     g_session[DES_MAX_NODES];
static uint8_t  g_digest[32];                     // of every node's KEY: the transcript
static uint8_t  g_commit[32];                     // a supervisor node's commitment; the plant's is 0
static uint32_t g_tx = 0, g_rx = 0, g_resent = 0, g_nacks = 0, g_auth_bad = 0, g_cfg_bad = 0;
static bool     g_halt = false, g_done = false;
static const char* g_halt_why = "";
static uint32_t g_t_key = 0, g_t_key_answer = 0;

static Frame g_txf;                                // the frame being built and sent
static void frame_init(Frame& f, uint8_t type, uint8_t dst, uint32_t seq, uint16_t chunk,
                       uint16_t nchunks, uint16_t count) {
    memset(f.b, 0, sizeof(f.b));
    SplitHdr* h = f.h();
    h->magic = SPLIT_MAGIC; h->type = type; h->src = (uint8_t)g_me; h->dst = dst;
    h->chunk = chunk; h->nchunks = nchunks; h->count = count;
    h->epoch = g_epoch; h->peer = dst < DES_MAX_NODES ? g_epochs[dst] : 0;
    h->cfg = g_cfg; h->seq = seq;
}
static void gcm_nonce(const uint8_t* hdr, uint8_t iv[12]) {
    const SplitHdr* h = (const SplitHdr*)hdr;
    memcpy(iv, &h->epoch, 4); memcpy(iv + 4, &h->ctr, 4); iv[8] = h->src; iv[9] = h->dst; iv[10] = iv[11] = 0;
}
// KEY travels in clear, signed (send_key); every other frame is encrypted with
// AES-256-GCM under the session key of its direction: an observer of the
// network sees its header and its size, the same for every frame.
static uint32_t g_ctr = 0;
static void halt(const char* why);
static void frame_send(Frame& f) {
    if (f.h()->type != T_KEY) {
        f.h()->ctr = ++g_ctr;
        if (cr_seal(f.h()->dst, f.b, sizeof(SplitHdr), f.p(), SPLIT_PAYLOAD, f.b + DES_FRAME_BYTES - DES_TAG_BYTES)) {
            halt("encryption of a frame failed"); return;
        }
    }
    for (int tries = 0; tries < 50; ++tries) {             // the TX queue may be full
        if (DES_TRANSPORT_IMPL.send(f.b, DES_FRAME_BYTES)) { ++g_tx; break; }
        des_sleep_ms(2);
    }
    des_pace();
}
static void send_simple(uint8_t type, uint8_t dst, uint32_t seq, const void* pl = nullptr, int len = 0) {
    Frame& f = g_txf; frame_init(f, type, dst, seq, 0, 1, 0);
    if (pl) memcpy(f.p(), pl, len);
    frame_send(f);
}
// Checks a received frame and decrypts its payload in place.
static bool frame_ok(Frame& f) {
    const SplitHdr* h = f.h();
    if (h->type == T_KEY) return true;                     // checked by its signature
    if (h->src >= NN || !g_session[h->src]) return false;
    return cr_open(h->src, f.b, sizeof(SplitHdr), f.p(), SPLIT_PAYLOAD, f.b + DES_FRAME_BYTES - DES_TAG_BYTES) == 0;
}

// Which frames of a multi-frame message have arrived.
struct RxSet {
    uint32_t seq = 0; uint8_t type = 0; int n = 0, have = 0;
    std::vector<uint8_t> got; uint32_t t_first = 0, t_last = 0;
    void reset(uint8_t ty, uint32_t s) { type = ty; seq = s; n = 0; have = 0; got.clear(); t_first = t_last = des_millis(); }
    bool mark(const SplitHdr* h) {                         // true if new
        if (n == 0) { n = h->nchunks; got.assign(n, 0); }
        if (h->nchunks != n || h->chunk >= n || got[h->chunk]) return false;
        if (have == 0) t_first = des_millis();
        got[h->chunk] = 1; ++have; t_last = des_millis(); return true;
    }
    bool complete() const { return n > 0 && have == n; }
};

// NACK: the type and step of the message, and a bitmap of the frames missing
// (an empty bitmap means "all of them").
static void send_nack(const RxSet& r, int dst) {
    Frame& f = g_txf; frame_init(f, T_NACK, (uint8_t)dst, r.seq, 0, 1, 0);
    uint8_t* p = f.p(); p[0] = r.type;
    uint16_t n = (uint16_t)r.n; memcpy(p + 2, &n, 2);
    for (int i = 0; i < r.n && 4 + i / 8 < SPLIT_PAYLOAD; ++i)
        if (!r.got[i]) p[4 + i / 8] |= (uint8_t)(1u << (i % 8));
    ++g_nacks;
    frame_send(f);
}
static bool nack_wants(const Frame& f, int chunk) {
    const uint8_t* p = f.p(); uint16_t n; memcpy(&n, p + 2, 2);
    if (n == 0) return true;
    return chunk < n && (p[4 + chunk / 8] >> (chunk % 8)) & 1;
}

static void halt(const char* why) {
    if (g_halt) return;
    g_halt = true; g_halt_why = why; g_in_step = false;
    DES_LOG("\n[HALT] %s\n", why);
}

// KEY: this node's share and its proof, its commitment for the audit and its
// ephemeral public key E_j (zero for the plant), signed with its identity key
// together with the header (node, epoch, configuration).
static void send_key() {
    Frame& f = g_txf; frame_init(f, T_KEY, DST_ALL, 0, 0, 1, 0);
    memcpy(f.p(), g_keys[g_me], KEY_PAY);
    if (cr_sign(f.b, sizeof(SplitHdr) + KEY_PAY, f.p() + KEY_PAY)) { halt("signing failed"); return; }
    frame_send(f);
    g_t_key = des_millis();
}
static bool key_signed(const Frame& f) {
    return f.h()->src < NN && cr_verify(f.h()->src, f.b, sizeof(SplitHdr) + KEY_PAY, f.p() + KEY_PAY) == 0;
}

// The record of the run, for the audit. The plant and each supervisor node j
// chain a SHA-256 over every step, h_k = SHA-256(h_{k-1} || k || x_k || H(DECS) || T_k),
// where x_k is the event as it travelled to j (encrypted; EV_BOOT at boot) and
// H(DECS) the SHA-256 of the SHA-256 of every row j sent, in order,
// T_k the public part of the fresh randomness of the step (cr_fresh), from
// h_init = SHA-256("des_split record" || the digest of the KEYs || j). Node j
// signs every h_k (SIGN); the plant checks that it is what it sent and received.
static uint8_t g_chain[DES_MAX_NODES][32];
static void chain_start(int j) {
    uint8_t m[16 + 32 + 1];
    memcpy(m, "des_split record", 16); memcpy(m + 16, g_digest, 32); m[48] = (uint8_t)j;
    cr_sha256(m, sizeof(m), g_chain[j]);
}
typedef std::vector<uint8_t> Hashes;
static void chain_step(int j, uint32_t k, uint16_t x, const Hashes& hd, const uint8_t T[PT_RAW]) {
    uint8_t m[32 + 4 + 2 + 32 + PT_RAW];
    memcpy(m, g_chain[j], 32); memcpy(m + 32, &k, 4); memcpy(m + 36, &x, 2);
    if (hd.empty()) memset(m + 38, 0, 32); else cr_sha256(hd.data(), hd.size(), m + 38);
    memcpy(m + 70, T, PT_RAW);
    cr_sha256(m, sizeof(m), g_chain[j]);
}
// What node j signs for step k: "des_split signed" || j || k || h_k.
static void signed_msg(int j, uint32_t k, const uint8_t h[32], uint8_t m[53]) {
    memcpy(m, "des_split signed", 16); m[16] = (uint8_t)j; memcpy(m + 17, &k, 4); memcpy(m + 21, h, 32);
}
static void hex_out(const uint8_t* b, size_t n, char* out) {
    static const char d[] = "0123456789abcdef";
    for (size_t i = 0; i < n; ++i) { out[2 * i] = d[b[i] >> 4]; out[2 * i + 1] = d[b[i] & 15]; }
    out[2 * n] = 0;
}
// The event's encryption to node j at step k: its code XOR the first two bytes
// of HMAC(K, "event"); then K moves on (cr_ratchet), on both sides.
static uint16_t event_pad(int peer) {
    uint8_t ks[32]; cr_kdf(g_evk[peer], "event", ks);
    uint16_t v = (uint16_t)(ks[0] | (ks[1] << 8));
    memset(ks, 0, sizeof(ks));
    return v;
}

static void plant_start();
static void sup_start();
static void plant_handle(const Frame& f);
static void sup_handle(const Frame& f);

// Every node's KEY has come: the transcript, the sessions, the keys.
static void keys_complete() {
    std::vector<uint8_t> m((const uint8_t*)"des_split keys", (const uint8_t*)"des_split keys" + 14);
    for (int i = 0; i < NN; ++i) {
        m.insert(m.end(), (const uint8_t*)&g_epochs[i], (const uint8_t*)&g_epochs[i] + 4);
        m.insert(m.end(), g_keys[i], g_keys[i] + KEY_PAY);
    }
    cr_sha256(m.data(), m.size(), g_digest);
    if (g_me != DES_PLANT && cr_pair(g_me)) { halt("the key of the cells is invalid"); return; }
    for (int j = 0; j < NN; ++j) {
        if (j == g_me || (g_me != DES_PLANT && j != DES_PLANT)) continue;   // a star: all through the plant
        if (cr_session(j, g_digest)) { halt("no session keys"); return; }
        const uint8_t* E = g_keys[g_me == DES_PLANT ? j : g_me] + KEY_MSG + 32;
        if (cr_event_key(j, E, g_digest)) { halt("no event key"); return; }
        g_session[j] = true;
        chain_start(g_me == DES_PLANT ? j : g_me);
    }
    g_keys_done = true;
    char d[17]; hex_out(g_digest, 8, d);
    DES_LOG("[split] every node's key share checked; the cells of node j under (k_0 + k_j) G; transcript %s\n", d);
    if (g_me == DES_PLANT) plant_start(); else sup_start();
}
// A KEY: a new node's is checked and kept; a known node with another epoch
// restarted. Each node sends its KEY every half second until it has every
// node's, and then again (at most twice a second) to any node still asking.
static void on_key(const Frame& f) {
    const SplitHdr* h = f.h();
    int s = h->src;
    if (s >= NN || s == g_me) return;
    if (g_have_key[s]) {
        if (h->epoch != g_epochs[s]) {
            if (key_signed(f)) { DES_LOG("[!!] node %d restarted\n", s); halt("a node restarted: restart every node"); }
            return;
        }
    } else {
        if (!key_signed(f)) { ++g_auth_bad; return; }       // not that node
        if (cr_check_share(s, f.p())) { halt("a key share failed its check"); return; }
        memcpy(g_keys[s], f.p(), KEY_PAY); g_epochs[s] = h->epoch; g_have_key[s] = true; ++g_nkeys;
    }
    if (des_millis() - g_t_key_answer >= 500) { send_key(); g_t_key_answer = des_millis(); }
    if (!g_keys_done && g_nkeys == NN) keys_complete();
}

// Receive every waiting frame that is ours, authentic and for this cell.
static int drain() {
    static Frame f;
    int got = 0;
    while (DES_TRANSPORT_IMPL.poll(f.b, DES_FRAME_BYTES)) {
        ++got;
        const SplitHdr* h = f.h();
        if (h->magic != SPLIT_MAGIC || h->src == g_me || (h->dst != g_me && h->dst != DST_ALL)) continue;
        if (g_loss_pct && (int)(cr_random32() % 100) < g_loss_pct) continue;   // a test of the resends
        if (!frame_ok(f)) { if (h->src < NN && g_session[h->src]) ++g_auth_bad; continue; }
        if (h->cfg != g_cfg) {
            if (g_cfg_bad++ == 0)
                DES_LOG("[!!] a node with a different configuration (%08x, mine %08x): "
                        "every node must be built from the same header and deployment\n",
                        (unsigned)h->cfg, (unsigned)g_cfg);
            continue;
        }
        ++g_rx;
        if (h->type == T_KEY) { on_key(f); continue; }
        if (h->peer != g_epoch || h->epoch != g_epochs[h->src]) continue;   // not this boot's
        if (g_me == DES_PLANT) plant_handle(f); else sup_handle(f);
    }
    return got;
}

// Statistics: the mean, standard deviation, minimum and maximum of a series.
struct Stat {
    double n = 0, s = 0, s2 = 0, lo = 1e300, hi = 0;
    void add(double v) { n += 1; s += v; s2 += v * v; if (v < lo) lo = v; if (v > hi) hi = v; }
    double mean() const { return n ? s / n : 0; }
    double sd() const { return n > 1 ? sqrt(std::max(0.0, (s2 - s * s / n) / (n - 1))) : 0; }
};
// =============================================================================
// 4. The plant node: its key share, the events, the decisions
// =============================================================================

enum PPhase { P_KEY, P_STEP, P_WAIT };
struct PNode {
    RxSet decs;
    std::vector<int> expect;                 // the rows it sends this step, in order
    uint16_t x = (uint16_t)EV_BOOT;          // the event as it travelled to it (encrypted)
    Frame stepf; bool has_stepf = false;     // STEP, kept to send the same bytes again
    uint32_t t_step = 0, t_nack = 0;
    uint32_t gap_ms = 0, first_ms = 0;       // fastest mean gap between rows; slowest first row
    Hashes hd;                               // its rows this step, for the record
    uint8_t  sign[SIGN_PAY];
    uint32_t sign_k = 0xFFFFFFFFu;
    bool     recorded = false;
    bool     sig_queued = false;             // its SIGN of this step handed to its unit
    std::atomic<int> sig_result{0};          // the unit's verdict: 1 valid, 2 invalid
    uint32_t ready = 0;                      // READY(k): its stock for step k is ready
};
static PPhase   p_phase = P_KEY;
static uint32_t p_k = 0;                     // step; 0 = boot decisions
static int      p_ev = -1;                   // event of step p_k
static PNode    p_nodes[DES_MAX_NODES];
static std::vector<uint8_t> p_row;           // per row: its sum and D, as received
static std::vector<int8_t>  p_bit;           // per row: its last decision, 1 = allowed
static std::atomic<int>     p_done{0};       // rows tested this step, by the units
static int      p_expect = 0;
static int8_t   p_dec[EVENT_COUNT];          // 1 allowed, 0 not
// The timers of the uncontrollable events (unctrl_ms): an uncontrollable
// event that the decisions say is possible (with the plants in the nodes,
// from the encrypted plant) is ARMED at the moment the event of that step was
// sent, the start of the operation, and happens unctrl_ms later. It is LATE
// if the plant node was not ready for it then (the supervisors had not yet
// updated and decided): the real-time requirement of the deployment.
static bool     p_arm_on[EVENT_COUNT];
static uint32_t p_arm_t[EVENT_COUNT];
static uint32_t p_unc_fired = 0, p_unc_late = 0, p_late_max = 0, p_wait_since = 0;
static uint64_t p_wait_ms = 0, p_late_sum = 0;
static std::vector<int> p_q, p_qref, p_qpl;  // the oracle: states in clear
static uint32_t p_records = 0, p_signed = 0, p_t_progress = 0;   // records checked; of them, signatures verified
static int      p_pass = 0, p_fail = 0, p_checked = 0;
static uint64_t p_t0 = 0, p_zt_us = 0, p_first_us = 0;
static std::atomic<uint64_t> p_zt_us_units{0};
static Stat     st_total, st_zt, st_first;
static uint32_t p_steps = 0, p_rng = 0;
static std::atomic<uint32_t> p_rows_tested{0};

// The plant side has one UNIT per supervisor node — with the localized
// supervisors, the input/output of the components that node controls — and
// the units work in parallel: each tests the rows of its node as they arrive
// (V + D - k_0 U) and checks its node's signed record. A unit has its own copy
// of the curve and its own random generator, so that the units share nothing
// but the queue of their node and the plant's share. On the boards each unit
// would be a core or a board of its own.
// With DES_CORES = 2 every unit has two cores (two threads on its queue).
struct Job { int row; };                     // a row to test; -1: the node's SIGN of this step
struct UnitQ { std::mutex m; std::condition_variable cv; std::deque<Job> q; };
static UnitQ* p_queues[DES_MAX_NODES];
static int    g_cores = 1;
struct Unit {
    int j = 0;
    UnitQ* uq = nullptr;
    mbedtls_ecp_group grp; mbedtls_mpi negk, one;
    mbedtls_ctr_drbg_context drbg; mbedtls_entropy_context ent;
    mbedtls_ecp_point idpub;
};
static void unit_push(int j, Job jb) {
    UnitQ* q = p_queues[j];
    { std::lock_guard<std::mutex> lk(q->m); q->q.push_back(jb); }
    q->cv.notify_one();
}
static uint32_t p_t_run0 = 0, p_t_run = 0;   // first event .. last decision, signatures included

static int sup_count() { return NN - 1; }

static void print_bits(const char* label, const int8_t* d) {
    char nm[16];
    DES_LOG("  %-8s", label);
    for (int e = 0; e < EVENT_COUNT; ++e)
        if ((g_ctrl >> e) & 1) DES_LOG(" %s:%d", ev_name(e, nm), d[e]);
    DES_LOG("\n");
}

// What the plant can do now: its components (LOC header), or, without them,
// the supervisors' own tables (which embed the plant).
static bool possible(int e) {
    if (!g_Fpl.empty()) {
        for (size_t f = 0; f < g_Fpl.size(); ++f) if (in_alpha(g_Fpl[f], e) && step_of(g_Fpl[f], e, p_qpl[f]) < 0) return false;
        return true;
    }
    for (size_t f = 0; f < g_F.size(); ++f) if (in_alpha(g_F[f], e) && step_of(g_F[f], e, p_q[f]) < 0) return false;
    return true;
}
// The reference decision, in clear: the local modular supervisors for the
// localized and the reduced ones, the family's own tables otherwise.
static int8_t reference(int e) {
    const std::vector<Factor>& R = g_Fref.empty() ? g_F : g_Fref;
    const std::vector<int>& q = g_Fref.empty() ? p_q : p_qref;
    for (size_t f = 0; f < R.size(); ++f) if (in_alpha(R[f], e) && !enabled(R[f], e, q[f])) return 0;
    return 1;
}
// What can happen now: with the plants in the nodes, what the encrypted plant
// and controllers decided; else the plant in clear and, if controllable, the
// supervisors' decision.
static bool avail(int e) {
    return g_dep.plants_in_nodes ? p_dec[e] != 0 : possible(e) && (!((g_ctrl >> e) & 1) || p_dec[e]);
}
static bool due(int e, uint32_t now) { return p_arm_on[e] && now - p_arm_t[e] >= g_dep.unctrl_ms; }
#define EV_WAIT (-2)                         // an uncontrollable event will happen: its timer runs
// The next event: of the trace, or the planner's, drawn among the events that
// can happen. With the timers (unctrl_ms) the planner fires an uncontrollable
// event when its timer ends (the oldest first) and otherwise draws among the
// controllable events allowed; the trace waits for the timer of each
// uncontrollable event it has.
static int choose_event() {
    uint32_t now = des_millis();
    if (!g_dep.steps) {
        int e = pm_u16(SIM_SEQ, p_k);
        if (g_dep.unctrl_ms && !((g_ctrl >> e) & 1) && p_arm_on[e] && !due(e, now)) return EV_WAIT;
        return e;
    }
    int cand[EVENT_COUNT], n = 0;
    if (g_dep.unctrl_ms) {
        int best = -1; bool armed = false;
        for (int e = 0; e < EVENT_COUNT; ++e) {
            if ((g_ctrl >> e) & 1 || !p_arm_on[e]) continue;
            armed = true;
            if (due(e, now) && (best < 0 || (int32_t)(p_arm_t[e] - p_arm_t[best]) < 0)) best = e;
        }
        if (best >= 0) return best;
        // A controllable event is held back while a timer would end before its
        // step does (the mean step so far): the uncontrollable one goes first.
        uint32_t need = (uint32_t)(st_total.n ? st_total.mean() + 0.5 : 0.0);
        for (int e = 0; e < EVENT_COUNT; ++e)
            if (!((g_ctrl >> e) & 1) && p_arm_on[e] && p_arm_t[e] + g_dep.unctrl_ms - now <= need) return EV_WAIT;
        for (int e = 0; e < EVENT_COUNT; ++e) if ((g_ctrl >> e) & 1 && avail(e)) cand[n++] = e;
        if (n == 0) return armed ? EV_WAIT : -1;
    } else {
        for (int e = 0; e < EVENT_COUNT; ++e) if (avail(e)) cand[n++] = e;
        if (n == 0) return -1;
    }
    p_rng ^= p_rng << 13; p_rng ^= p_rng >> 17; p_rng ^= p_rng << 5;     // xorshift32
    return cand[p_rng % (uint32_t)n];
}

static void begin_step() {
    p_row.assign(g_rows.size() * DECS_ITEM, 0);
    p_done.store(0); p_zt_us_units.store(0); p_expect = 0;
    for (int j = 1; j < NN; ++j) {
        PNode& nd = p_nodes[j];
        step_rows(j, p_k, p_ev, nd.expect);
        p_expect += (int)nd.expect.size();
        nd.decs.reset(T_DECS, p_k);
        nd.hd.assign((size_t)32 * nd.expect.size(), 0);
        nd.t_step = nd.t_nack = des_millis();
        nd.recorded = false; nd.sig_queued = false; nd.sig_result.store(0);
    }
    p_zt_us = 0; p_first_us = 0;
    p_t0 = des_micros(); p_t_progress = des_millis();
}

static void plant_start() {
    DES_LOG("[split] the supervisor nodes encrypt their initial states; boot decisions\n");
    p_k = 0; p_ev = -1;
    for (int j = 1; j < NN; ++j) p_nodes[j].x = (uint16_t)EV_BOOT;
    begin_step();
    p_phase = P_STEP;
}

static void print_summary();
static bool next_step() {                          // true if it sent an event (or finished)
    if (p_k == (uint32_t)total_steps()) {
        p_t_run = des_millis() - p_t_run0;
        for (int i = 0; i < 3; ++i) for (int j = 1; j < NN; ++j) send_simple(T_FIN, (uint8_t)j, p_k);
        g_done = true;
        print_summary();
        return true;
    }
    int e = choose_event();
    char nm[16];
    uint32_t now = des_millis();
    if (e == EV_WAIT) { if (!p_wait_since) p_wait_since = now ? now : 1; return false; }
    if (p_wait_since) { p_wait_ms += now - p_wait_since; p_wait_since = 0; }
    if (e < 0) { halt("the planner found no event the plant can do: blocking"); return true; }
    ev_name(e, nm);
    if ((g_dep.plants_in_nodes || ((g_ctrl >> e) & 1)) && !p_dec[e]) {
        DES_LOG("[!!] the trace fires %s, which the supervisors disable\n", nm);
        halt("trace not admissible"); return true;
    }
    if (!possible(e)) { DES_LOG("[!!] %s is impossible in the plant's state\n", nm); halt("trace not admissible"); return true; }
    if (g_dep.unctrl_ms && !((g_ctrl >> e) & 1) && p_arm_on[e]) {    // its timer ended: how late the plant node was
        // (with the trace the order is fixed, and an event waits for the ones before it: no lateness)
        uint32_t late = g_dep.steps ? now - p_arm_t[e] - g_dep.unctrl_ms : 0;
        ++p_unc_fired; p_late_sum += late; p_late_max = std::max(p_late_max, late);
        if (late > 2) ++p_unc_late;
        DES_LOG("[timer] %s after %u ms (%u ms late)\n", nm, (unsigned)(now - p_arm_t[e]), (unsigned)late);
    }
    for (size_t f = 0; f < g_F.size(); ++f)    if (in_alpha(g_F[f], e))    p_q[f]    = step_of(g_F[f], e, p_q[f]);
    for (size_t f = 0; f < g_Fref.size(); ++f) if (in_alpha(g_Fref[f], e)) p_qref[f] = step_of(g_Fref[f], e, p_qref[f]);
    for (size_t f = 0; f < g_Fpl.size(); ++f)  if (in_alpha(g_Fpl[f], e))  p_qpl[f]  = step_of(g_Fpl[f], e, p_qpl[f]);
    if (p_k == 0) p_t_run0 = des_millis();

    ++p_k; p_ev = e;
    begin_step();
    p_phase = P_STEP;
    g_in_step = true;
    // The event to every node, each under its own key: a node that does not
    // have it in its alphabet is told only that (local events), and every
    // node gets one frame of the same size, so the network sees no difference.
    for (int j = 1; j < NN; ++j) {
        PNode& nd = p_nodes[j];
        uint16_t code = (g_dep.local_events && !((g_node_alpha[j] >> e) & 1)) ? (uint16_t)EV_NONE : (uint16_t)e;
        nd.x = (uint16_t)(code ^ event_pad(j));
        cr_ratchet(g_evk[j]);
        Frame& f = nd.stepf; frame_init(f, T_STEP, (uint8_t)j, p_k, 0, 1, 1);
        memcpy(f.p(), &nd.x, 2);
        Frame out = f;                             // sealed copy; the kept one is sealed anew if resent
        frame_send(out);
        nd.has_stepf = true;
    }
    if (p_expect == 0) {                           // changed rows and no controller moved
        g_in_step = false;
    }
    return true;
}

// Every expected row of step p_k is tested.
static void decided() {
    g_in_step = false;
    p_zt_us = p_zt_us_units.load();
    uint64_t total = des_micros() - p_t0;
    for (int e = 0; e < EVENT_COUNT; ++e) p_dec[e] = 1;
    for (size_t r = 0; r < g_rows.size(); ++r) if (!p_bit[r]) p_dec[g_rows[r].ev] = 0;
    if (g_dep.unctrl_ms) {                         // the timers: started when this step's event was sent
        uint32_t sent = (uint32_t)(p_t0 / 1000ULL);
        for (int e = 0; e < EVENT_COUNT; ++e) {
            if ((g_ctrl >> e) & 1) continue;
            bool on = avail(e);                        // an event that just happened and can again starts again
            if (on && (!p_arm_on[e] || e == p_ev)) { p_arm_on[e] = true; p_arm_t[e] = sent; }
            else if (!on) p_arm_on[e] = false;
        }
    }
    int8_t oracle[EVENT_COUNT];
    bool ok = true;
    for (int e = 0; e < EVENT_COUNT; ++e) {
        oracle[e] = reference(e);
        if (g_dep.plants_in_nodes) {               // every event: possible in the plant and allowed
            int8_t want = possible(e) && (!((g_ctrl >> e) & 1) || oracle[e]);
            ++p_checked;
            if (want != p_dec[e]) ok = false;
            continue;
        }
        if (!((g_ctrl >> e) & 1)) continue;
        if (!g_Fpl.empty() && !possible(e)) continue;   // a decision on what cannot happen is moot
        ++p_checked;
        if (oracle[e] != p_dec[e]) ok = false;
    }
    if (ok) ++p_pass; else ++p_fail;
    char nm[16];
    if (p_k == 0) DES_LOG("\n-- Boot: decisions in the initial state --\n");
    else DES_LOG("\n-- Step %u | Event: %s --\n", (unsigned)p_k, ev_name(p_ev, nm));
    print_bits("[Oracle]", oracle);
    print_bits("[HE]", p_dec);
    if (p_k > 0) {
        double ms = total / 1000.0;
        DES_LOG("  Time: %.1f ms  (first row at %.1f | zero tests %.1f, %d rows)  %s\n", ms,
                p_first_us / 1000.0, p_zt_us / 1000.0, p_expect, ok ? "OK" : "MISMATCH");
        st_total.add(ms); st_zt.add(p_zt_us / 1000.0); st_first.add(p_first_us / 1000.0);
        ++p_steps;
    } else {
        DES_LOG("  %s\n", ok ? "OK" : "MISMATCH");
    }
    if (p_k > 0) {                                 // what an observer of the network sees of each node
        DES_LOG("  [timing] %u %s", (unsigned)p_k, ev_name(p_ev, nm));
        for (int j = 1; j < NN; ++j) {
            const PNode& nd = p_nodes[j];
            if (nd.decs.have) DES_LOG(" %d:%u/%u/%d", j, (unsigned)(nd.decs.t_first - nd.t_step),
                                      (unsigned)(nd.decs.t_last - nd.t_step), nd.decs.have);
            else DES_LOG(" %d:-/-/0", j);
        }
        DES_LOG("\n");
    }
    for (int j = 1; j < NN; ++j) {
        PNode& nd = p_nodes[j];
        if (nd.decs.have > 1) {
            uint32_t g = (nd.decs.t_last - nd.decs.t_first) / (uint32_t)(nd.decs.have - 1);
            if (nd.gap_ms == 0 || g < nd.gap_ms) nd.gap_ms = g;
        }
        if (nd.decs.have > 0) nd.first_ms = std::max(nd.first_ms, nd.decs.t_first - nd.t_step);
    }
    p_phase = P_WAIT;                              // the next event, once signed and ready
}

// The SIGN of node j for step p_k: its h_k must be the plant's (checked
// here), and its signature valid (checked by the node's unit, in parallel
// with the others). The [audit] line is the plant's evidence.
static void check_record(int j) {
    PNode& nd = p_nodes[j];
    if (nd.recorded || nd.sign_k != p_k) return;                   // not here yet
    if (!nd.sig_queued) {
        chain_step(j, p_k, nd.x, nd.hd, nd.sign + SIGN_T);         // once: then the record is accepted, queued or refused
        if (memcmp(nd.sign, g_chain[j], 32) != 0) { halt("a supervisor node signed a record that differs from what the plant exchanged"); return; }
        bool signed_ = false;
        for (int i = 0; i < SIG_BYTES; ++i) signed_ |= nd.sign[32 + i] != 0;
        if (!signed_) {
            if (sign_due(p_k)) { halt("a supervisor node did not sign a record it had to sign"); return; }
            nd.recorded = true; ++p_records;                      // the hash chain, checked: signed later
            return;
        }
        nd.sig_queued = true;
        unit_push(j, Job{-1});
        return;
    }
    int v = nd.sig_result.load();
    if (v == 0) return;
    if (v != 1) { halt("a supervisor node's signature of the step is wrong"); return; }
    nd.recorded = true; ++p_records; ++p_signed;
    char h[65], sg[2 * SIG_BYTES + 1];
    hex_out(nd.sign, 32, h); hex_out(nd.sign + 32, SIG_BYTES, sg);
    DES_LOG("[audit] %d %u %s %s\n", j, (unsigned)p_k, h, sg);
}

// A unit's own point arithmetic (its copy of the curve).
static int u_from_raw(Unit* u, const uint8_t* raw, mbedtls_ecp_point* P) {
    if (pt_raw_is_inf(raw)) return mbedtls_ecp_set_zero(P);
    uint8_t b[1 + PT_RAW]; b[0] = 0x04; memcpy(b + 1, raw, PT_RAW);
    int ret = mbedtls_ecp_point_read_binary(&u->grp, P, b, sizeof(b));
    if (ret == 0) ret = mbedtls_ecp_check_pubkey(&u->grp, P);
    return ret;
}
static int u_add(Unit* u, mbedtls_ecp_point* R, mbedtls_ecp_point* A, mbedtls_ecp_point* B) {
    if (mbedtls_ecp_is_zero(A)) return mbedtls_ecp_copy(R, B);
    if (mbedtls_ecp_is_zero(B)) return mbedtls_ecp_copy(R, A);
    return mbedtls_ecp_muladd(&u->grp, R, &u->one, A, &u->one, B);
}
// V + D - k_0 U: 1 if the row encrypts a nonzero value, 0 if zero, < 0 on error.
static int u_zero_test(Unit* u, const uint8_t cell[CELL_RAW], const uint8_t D[PT_RAW]) {
    mbedtls_ecp_point U, R, P, T;
    mbedtls_ecp_point_init(&U); mbedtls_ecp_point_init(&R); mbedtls_ecp_point_init(&P); mbedtls_ecp_point_init(&T);
    int ret = u_from_raw(u, cell, &U);
    if (ret == 0) ret = u_from_raw(u, cell + PT_RAW, &R);
    if (ret == 0) ret = u_from_raw(u, D, &P);
    if (ret == 0) ret = u_add(u, &T, &R, &P);
    if (ret == 0) ret = mbedtls_ecp_is_zero(&U) ? mbedtls_ecp_set_zero(&P)
                      : mbedtls_ecp_mul(&u->grp, &P, &u->negk, &U, mbedtls_ctr_drbg_random, &u->drbg);
    if (ret == 0) ret = u_add(u, &R, &T, &P);
    int bit = ret == 0 ? (mbedtls_ecp_is_zero(&R) ? 0 : 1) : (ret < 0 ? ret : -1);
    mbedtls_ecp_point_free(&U); mbedtls_ecp_point_free(&R); mbedtls_ecp_point_free(&P); mbedtls_ecp_point_free(&T);
    return bit;
}
// Schnorr: zG - cX = R, on the unit's curve.
static int u_schnorr_check(Unit* u, const uint8_t* pre, size_t n, const uint8_t sig[SIG_BYTES]) {
    mbedtls_ecp_point R, T; mbedtls_ecp_point_init(&R); mbedtls_ecp_point_init(&T);
    mbedtls_mpi c, nc, z, x; mbedtls_mpi_init(&c); mbedtls_mpi_init(&nc); mbedtls_mpi_init(&z); mbedtls_mpi_init(&x);
    std::vector<uint8_t> m(pre, pre + n); m.insert(m.end(), sig, sig + PT_RAW);
    uint8_t h[32];
    int ret = u_from_raw(u, sig, &R);
    if (ret == 0) ret = mbedtls_mpi_read_binary(&z, sig + PT_RAW, SC_BYTES);
    if (ret == 0) ret = mbedtls_md(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), m.data(), m.size(), h);
    if (ret == 0) ret = mbedtls_mpi_read_binary(&x, h, sizeof(h));
    if (ret == 0) ret = mbedtls_mpi_mod_mpi(&c, &x, &u->grp.N);
    if (ret == 0) ret = mbedtls_mpi_sub_mpi(&nc, &u->grp.N, &c);
    if (ret == 0) ret = mbedtls_ecp_muladd(&u->grp, &T, &z, &u->grp.G, &nc, &u->idpub);
    if (ret == 0 && mbedtls_ecp_point_cmp(&T, &R) != 0) ret = -1;
    mbedtls_ecp_point_free(&R); mbedtls_ecp_point_free(&T);
    mbedtls_mpi_free(&c); mbedtls_mpi_free(&nc); mbedtls_mpi_free(&z); mbedtls_mpi_free(&x);
    return ret;
}
static void unit_main(Unit* u) {
    for (;;) {
        Job jb;
        {
            UnitQ* q = u->uq;
            std::unique_lock<std::mutex> lk(q->m);
            q->cv.wait(lk, [q] { return !q->q.empty(); });
            jb = q->q.front(); q->q.pop_front();
        }
        PNode& nd = p_nodes[u->j];
        if (jb.row < 0) {                                          // the node's signed record
            uint8_t m[53];
            signed_msg(u->j, nd.sign_k, nd.sign, m);
            t_emu = true;
            int ret = u_schnorr_check(u, m, sizeof(m), nd.sign + 32);
            t_emu = false;
            nd.sig_result.store(ret == 0 ? 1 : 2);
            continue;
        }
        uint64_t t0 = des_micros();
        const uint8_t* it = &p_row[(size_t)jb.row * DECS_ITEM];
        int bit = u_zero_test(u, it + 2, it + 2 + CELL_RAW);
        EMU(EMU_ZT, 0, t0);
        p_bit[jb.row] = (int8_t)(bit < 0 ? 2 : bit);               // 2: failed (halts in the main loop)
        p_zt_us_units += des_micros() - t0;
        ++p_rows_tested;
        p_done.fetch_add(1);
    }
}
static void units_start() {
    for (int j = 1; j < NN; ++j) {
      p_queues[j] = new UnitQ();
      for (int core = 0; core < g_cores; ++core) {
        Unit* u = new Unit(); u->j = j; u->uq = p_queues[j];
        mbedtls_ecp_group_init(&u->grp); mbedtls_mpi_init(&u->negk); mbedtls_mpi_init(&u->one);
        mbedtls_ctr_drbg_init(&u->drbg); mbedtls_entropy_init(&u->ent); mbedtls_ecp_point_init(&u->idpub);
        mbedtls_ecp_group_load(&u->grp, DES_ECP_ID);
        mbedtls_mpi_copy(&u->negk, &g_neg_k); mbedtls_mpi_lset(&u->one, 1);
        mbedtls_ecp_copy(&u->idpub, &g_idpub[j]);
        char pers[32]; snprintf(pers, sizeof(pers), "des_split unit %d core %d", j, core);
        mbedtls_ctr_drbg_seed(&u->drbg, mbedtls_entropy_func, &u->ent, (const uint8_t*)pers, strlen(pers));
        std::thread(unit_main, u).detach();
      }
    }
}

static void plant_handle(const Frame& f) {
    const SplitHdr* h = f.h();
    int j = h->src;
    if (j < 1 || j >= NN) return;
    PNode& nd = p_nodes[j];
    if (g_done) {                                  // a node that missed the end
        if (h->type == T_READY || h->type == T_SIGN) send_simple(T_FIN, (uint8_t)j, p_k);
        return;
    }
    switch (h->type) {
    case T_READY:
        if (h->seq > nd.ready) nd.ready = h->seq;
        break;
    case T_SIGN:
        if (h->seq == p_k && !nd.recorded) { memcpy(nd.sign, f.p(), SIGN_PAY); nd.sign_k = h->seq; }
        break;
    case T_DECS: {
        int n = (int)nd.expect.size();
        if (p_phase != P_STEP || h->seq != p_k || h->count != 1 || h->nchunks != n || h->chunk >= n) return;
        const uint8_t* it = f.p();
        uint16_t r; memcpy(&r, it, 2);
        if (r != nd.expect[h->chunk]) { halt("a node sent a row it does not hold"); return; }
        if (!nd.decs.mark(h)) return;
        if (p_first_us == 0) p_first_us = des_micros() - p_t0;
        p_t_progress = des_millis();
        memcpy(&p_row[(size_t)r * DECS_ITEM], it, DECS_ITEM);
        cr_sha256(it, DECS_ITEM, &nd.hd[(size_t)32 * h->chunk]);
        unit_push(j, Job{(int)r});
        break;
    }
    }
}

// The same factors unencrypted on this node: their moves and their decisions
// along the trace, from the tables, repeated so that the microseconds of a
// step can be measured. The baseline of the encrypted step.
static double p_clear_us = 0;
static void bench_clear() {
    const int R = 100;
    uint32_t steps = 0, allowed = 0;
    uint64_t t0 = des_micros();
    std::vector<int> q(g_F.size());
    for (int rep = 0; rep < R; ++rep) {
        for (size_t f = 0; f < g_F.size(); ++f) q[f] = initial(g_F[f]);
        for (int k = 0; k < SIM_SEQ_LEN; ++k) {
            int e = pm_u16(SIM_SEQ, k);
            for (size_t f = 0; f < g_F.size(); ++f) {
                if (!in_alpha(g_F[f], e)) continue;
                int to = step_of(g_F[f], e, q[f]);
                if (to < 0) return;                // not admissible: next_step() says so
                q[f] = to;
            }
            for (const Row& r : g_rows) allowed += enabled(g_F[r.f], r.ev, q[r.f]);
            ++steps;
        }
        DES_YIELD();
    }
    uint64_t t = des_micros() - t0;
    volatile uint32_t sink = allowed; (void)sink;
    p_clear_us = steps ? (double)t / steps : 0.0;
    DES_LOG("[clear] the same factors unencrypted on this node: %.2f us per step"
            " (%u steps of the trace)\n", p_clear_us, (unsigned)steps);
}

static void print_summary() {
    int st = 0; for (const Factor& f : g_F) st += f.n;
    DES_LOG("\n============================================\n");
    DES_LOG("  SPLIT — plant node (its key share, the events, the decisions)\n");
    DES_LOG("============================================\n");
    DES_LOG("  supervisor  : %s, %s: %d factor(s), %d states, %d events (%d controllable), %d rows\n",
            family_name(g_dep.family), DES_DATA_HEADER, (int)g_F.size(), st, EVENT_COUNT,
            __builtin_popcountll(g_ctrl), (int)g_rows.size());
    DES_LOG("  nodes       : the plant and %d supervisor node(s); the cells of each under its key and the"
            " plant's; NIST P-%d\n", sup_count(), DES_CURVE);
    DES_LOG("  options     : re-randomize %s, constant work %s, %s rows, %s events\n",
            g_dep.rerand ? "on" : "off", g_dep.constwork ? "on" : "off",
            g_dep.changed_rows ? "changed" : "all", g_dep.local_events ? "local" : "all");
    DES_LOG("  trace       : %d of %d steps (%s); decisions %s (%d steps checked, %d failed; %d decisions)\n",
            (int)p_steps, total_steps(), g_dep.steps ? "planner" : "the header's", p_fail ? "FAIL" : "PASS",
            p_pass + p_fail, p_fail, p_checked);
    if (p_steps)
        DES_LOG("  per step    : %.1f ms (sd %.1f, %.1f .. %.1f), from the event to the decisions;"
                " first row at %.1f; zero tests %.1f ms\n",
                st_total.mean(), st_total.sd(), st_total.lo, st_total.hi, st_first.mean(), st_zt.mean());
    if (p_steps)
        DES_LOG("  per event   : %.1f ms (the %u events, from the first to the last decision, with the records,"
                " without the time spent waiting for a timer)\n",
                (double)(p_t_run - p_wait_ms) / p_steps, (unsigned)p_steps);
    if (g_dep.unctrl_ms)
        DES_LOG("  timers      : an uncontrollable event %u ms after the step that made it possible; %u fired,"
                " %u late (mean %.1f, max %u ms); %.1f s waiting, %.1f s in all\n",
                (unsigned)g_dep.unctrl_ms, (unsigned)p_unc_fired, (unsigned)p_unc_late,
                p_unc_fired ? (double)p_late_sum / p_unc_fired : 0.0, (unsigned)p_late_max,
                p_wait_ms / 1000.0, p_t_run / 1000.0);
    DES_LOG("  frames      : %u sent, %u received, %u resent, %u NACKs sent, "
            "%u failed authentication\n", (unsigned)g_tx, (unsigned)g_rx,
            (unsigned)g_resent, (unsigned)g_nacks, (unsigned)g_auth_bad);
    DES_LOG("  audit       : %u records of the supervisor nodes checked, %u of them signed and verified"
            " (the [audit] lines)\n", (unsigned)p_records, (unsigned)p_signed);
    DES_LOG("============================================\n");
}

static void plant_setup() {
    p_q.resize(g_F.size()); p_qref.resize(g_Fref.size()); p_qpl.resize(g_Fpl.size());
    for (size_t f = 0; f < g_F.size(); ++f) p_q[f] = initial(g_F[f]);
    for (size_t f = 0; f < g_Fref.size(); ++f) p_qref[f] = initial(g_Fref[f]);
    for (size_t f = 0; f < g_Fpl.size(); ++f) p_qpl[f] = initial(g_Fpl[f]);
    p_bit.assign(g_rows.size(), 1);
    p_rng = g_dep.seed ? g_dep.seed : 1;
    memset(g_commit, 0, sizeof(g_commit));
    if (cr_keygen(nullptr, g_keys[0])) { halt("key generation failed"); return; }
    memcpy(g_keys[0] + KEY_MSG, g_commit, 32);
    memset(g_keys[0] + KEY_MSG + 32, 0, PT_RAW);
    units_start();
    bench_clear();
}

static bool plant_loop() {                         // true if it did some work
    uint32_t now = des_millis();
    bool work = false;
    if (p_phase == P_STEP && now - p_t_progress > 600000) { halt("no progress for 10 minutes"); return false; }
    switch (p_phase) {
    case P_KEY:
        if (now - g_t_key > 500) send_key();
        break;
    case P_STEP: {
        if (p_done.load() == p_expect) {
            for (size_t r = 0; r < g_rows.size(); ++r) if (p_bit[r] == 2) { halt("zero test failed"); return false; }
            decided(); return true;
        }
        for (int j = 1; j < NN; ++j) {             // what is missing, asked for again
            PNode& nd = p_nodes[j];
            int n = (int)nd.expect.size();
            if (n == 0 || nd.decs.have == n) continue;
            if (nd.decs.have == 0) {
                // STEP or the first row lost: the same STEP again, or, at boot, a NACK for all
                uint32_t wait = 1000 + 2 * nd.first_ms;
                if (now - nd.t_step > wait) {
                    if (p_k > 0 && nd.has_stepf) { Frame out = nd.stepf; frame_send(out); ++g_resent; }
                    else { RxSet all; all.type = T_DECS; all.seq = p_k; send_nack(all, j); }
                    nd.t_step = now;
                }
            } else {
                // the rows come a gap apart: silence for twice the gap (and 300 ms) is a lost row
                uint32_t gap = nd.gap_ms;
                if (nd.decs.have > 1) gap = std::max(gap, (nd.decs.t_last - nd.decs.t_first) / (uint32_t)(nd.decs.have - 1));
                uint32_t wait = 300 + 2 * gap;
                if (now - nd.decs.t_last > wait && now - nd.t_nack > wait) { send_nack(nd.decs, j); nd.t_nack = now; }
            }
        }
        break;
    }
    case P_WAIT: {
        bool all = true, ready = true;
        for (int j = 1; j < NN; ++j) {
            check_record(j);
            all &= p_nodes[j].recorded; ready &= p_nodes[j].ready > p_k;
        }
        if (g_halt) break;
        if (all && (p_k == (uint32_t)total_steps() || ready)) work = next_step();
        break;
    }
    }
    return work;
}
// =============================================================================
// 5. A supervisor node: its factors' tables and encrypted states, its key share
// =============================================================================

enum SPhase { S_KEY, S_ROWS, S_BOOT, S_IDLE };
static SPhase   s_phase = S_KEY;
static uint32_t s_k = 0;
static uint16_t s_x = (uint16_t)EV_BOOT;     // the event of step s_k as it came (encrypted): for the record
static std::vector<uint8_t> s_c, s_new;      // the encrypted states of the node's factors; scratch
static std::vector<int>     s_rows;          // the rows of this step
static std::vector<int>     s_rowpos;        // per row of the node: its position (its Enc(0) in a bundle)
static std::vector<uint8_t> s_decs;          // this step's rows, kept for resends
static size_t   s_row_n = 0;
static Hashes   s_hd;
static uint8_t  s_sign[SIGN_PAY];
static uint32_t s_t_ready = 0, s_ready_sent = 0;
static uint64_t s_move_us = 0, s_row_us = 0, s_init_us = 0, s_pool_us = 0, s_boot_t0 = 0;
static uint32_t s_steps = 0, s_moved = 0, s_deficit_used = 0;
// The audit: all of this node's randomness comes from s_seed, committed to at
// boot together with its tables (g_commit): its share, its ephemeral key, its
// initial cells. The seed is erased once the initial state is encrypted. The
// encryptions of zero of step k come from z_k, with z_0 = HMAC-SHA256(seed,
// "des_split zeros"); before the bundle of step k is drawn, fresh randomness is
// mixed into z_k (cr_fresh, cr_mix), and z_{k+1} = ratchet(z_k) as soon as it is
// drawn. So a memory read gives neither the encryptions of zero of the past
// (the ratchet) nor those of the bundles not begun yet (the fresh randomness):
// only those in the stock. The auditor redoes z_k from T_k, in the record of
// step k, with its private key.
static uint8_t  s_seed[32];
static uint8_t  s_zk[32];                    // z of the next bundle to draw
static uint32_t s_zk_k = 0;                  // its step
// The STOCK: a bundle of encryptions of zero per step, drawn ahead and kept
// in RAM only, each used once and then erased: one per row of the node
// ("dz"), the largest deficit of an event ("z0"), and, with re-randomization,
// one per cell ("rr"). The bundles of the first pool_steps steps are drawn at
// boot; then, between events, the stock is topped up again to pool_steps
// bundles ahead, so that a run has no end. A step whose bundle is not ready
// draws it on the spot.
struct Bundle { uint32_t k = 0; std::vector<uint8_t> z; size_t made = 0; uint8_t T[PT_RAW] = {0}; };
// The fresh randomness of the bundle of step k; the auditor puts its own here.
static int fresh_draw(uint32_t, uint8_t T[PT_RAW], uint8_t x[SC_BYTES]) { return cr_fresh(T, x); }
static int (*g_fresh)(uint32_t k, uint8_t T[PT_RAW], uint8_t x[SC_BYTES]) = fresh_draw;
static std::vector<Bundle> s_stock;          // in order of step
static Bundle   s_cur;                       // this step's
static uint32_t s_pool_target = 0, s_items_idle = 0, s_items_step = 0, s_items_boot = 0;
static uint64_t s_items_idle_us = 0;

static const std::vector<int>& my_factors() { return g_node_factors[g_me]; }
static int my_nrows() { return (int)g_node_rows[g_me].size(); }
static size_t bundle_items() {
    return (size_t)my_nrows() + (size_t)g_node_deficit[g_me] + (g_dep.rerand ? (size_t)g_ncells[g_me] : 0);
}

// One more encryption of zero of the bundle being drawn (a new one if needed).
static void stock_one(int where) {               // 0 boot, 1 idle, 2 in a step
    uint64_t t0 = des_micros();
    if (s_stock.empty() || s_stock.back().made == bundle_items()) {
        Bundle b; b.k = s_zk_k; b.z.assign(bundle_items() * CW, 0); b.made = 0;
#ifndef DES_TEST_NO_FRESH                       // (a test only: the stock as it was before, see scripts/linkability.py)
        uint8_t x[SC_BYTES] = {0};
        if (g_fresh(b.k, b.T, x)) { halt("fresh randomness failed (the auditor's key?)"); return; }
        cr_mix(s_zk, b.k, b.T, x);
        mbedtls_platform_zeroize(x, sizeof(x));
#endif
        s_stock.push_back(std::move(b));
    }
    Bundle& b = s_stock.back();
    size_t i = b.made, R = (size_t)my_nrows(), D = (size_t)g_node_deficit[g_me];
    const char* tag = i < R ? "dz" : i < R + D ? "z0" : "rr";
    uint32_t idx = (uint32_t)(i < R ? i : i < R + D ? i - R : i - R - D);
    if (cr_enc_det(0, s_zk, tag, b.k, idx, &b.z[i * CW]) || cr_partial(&b.z[i * CW], &b.z[i * CW + CELL_RAW])) {
        halt("encryption of zero failed"); return;
    }
    if (++b.made == bundle_items()) { cr_ratchet(s_zk); ++s_zk_k; }   // z_{k+1}; z_k is gone
    if (where == 0) ++s_items_boot;
    else if (where == 1) { ++s_items_idle; s_items_idle_us += des_micros() - t0; }
    else ++s_items_step;
}
static bool stock_wants() {
    if (s_zk_k > (uint32_t)total_steps() && (s_stock.empty() || s_stock.back().made == bundle_items())) return false;
    return s_stock.size() < s_pool_target || s_stock.back().made < bundle_items();
}
static bool ready_for(uint32_t k) {
    return !s_stock.empty() && s_stock.front().k == k && s_stock.front().made == bundle_items();
}
// The bundle of step k, drawn on the spot if it is not ready.
static void wipe_bundle(Bundle& b) { mbedtls_platform_zeroize(b.z.data(), b.z.size()); }
static bool take_bundle(uint32_t k) {
    while (!g_halt && !ready_for(k)) {
        if (!s_stock.empty() && s_stock.front().k < k) { wipe_bundle(s_stock.front()); s_stock.erase(s_stock.begin()); continue; }
        stock_one(2);
    }
    if (g_halt) return false;
    s_cur = std::move(s_stock.front());             // moved, not copied: no second copy left behind
    s_stock.erase(s_stock.begin());
    return true;
}

// The new state of factor f for the event e (Moves, section 2), from the
// cells as they were; the deficit is filled from the bundle, in order.
static int move_factor(int f, int e, size_t& z0) {
    const Factor& fa = g_F[f];
    const Moves& mv = g_moves[(size_t)f * EVENT_COUNT + e];
    uint8_t* c = &s_c[(size_t)fa.off * CW];
    uint8_t* nw = &s_new[(size_t)fa.off * CW];
    memcpy(nw, c, (size_t)fa.n * CW);                         // the states that stay
    int ret = 0;
    for (size_t m = 0; m < mv.to.size() && ret == 0; ++m) {
        uint8_t* out = nw + (size_t)mv.to[m] * CW;
        if (mv.nsrc[m] == 1) { memcpy(out, c + (size_t)mv.src[mv.src0[m]] * CW, CW); continue; }
        uint64_t t1 = des_micros();
        std::vector<const uint8_t*> v;
        for (int s = 0; s < mv.nsrc[m]; ++s) v.push_back(c + (size_t)mv.src[mv.src0[m] + s] * CW);
        ret = cr_sum(v.data(), (int)v.size(), out);
        if (ret == 0) ret = pts_sum(v.data(), (int)v.size(), CELL_RAW, out + CELL_RAW);   // its W
        EMU(EMU_MERGE, mv.nsrc[m], t1);
    }
    size_t R = (size_t)my_nrows();
    for (size_t o = 0; o < mv.orphan.size() && ret == 0; ++o) {
        uint8_t* out = nw + (size_t)mv.orphan[o] * CW;
        if (o < mv.donor.size()) memcpy(out, c + (size_t)mv.donor[o] * CW, CW);   // the way back
        else {
            uint8_t* z = &s_cur.z[(R + z0++) * CW];
            memcpy(out, z, CW); memset(z, 0, CW);                   // a fresh Enc(0) with its W, used once
            ++s_deficit_used;
        }
    }
    memcpy(c, nw, (size_t)fa.n * CW);
    memset(nw, 0, (size_t)fa.n * CW);                         // the old state, erased
    return ret;
}

static void send_row(size_t i) {
    Frame& f = g_txf; frame_init(f, T_DECS, DES_PLANT, s_k, (uint16_t)i, (uint16_t)s_rows.size(), 1);
    memcpy(f.p(), &s_decs[i * DECS_ITEM], DECS_ITEM);
    frame_send(f);
}
// The record of step s_k (see chain_step), sent at every step and signed at
// the boot, every sign_every steps and at the last step (sign_due): h_k chains
// every earlier step, so a signature commits the node to all of them.
static void record_step() {
    chain_step(g_me, s_k, s_x, s_hd, s_cur.T);
    uint8_t m[53];
    signed_msg(g_me, s_k, g_chain[g_me], m);
    memset(s_sign, 0, sizeof(s_sign));
    memcpy(s_sign, g_chain[g_me], 32);
    memcpy(s_sign + SIGN_T, s_cur.T, PT_RAW);
    if (sign_due(s_k)) {
        t_emu = true;                               // the board signs between events too
        int ret = cr_sign(m, sizeof(m), s_sign + 32);
        t_emu = false;
        if (ret) { halt("signing failed"); return; }
    }
    send_simple(T_SIGN, DES_PLANT, s_k, s_sign, SIGN_PAY);
}
// A test of what reads of the node's memory between steps can relate: the
// first 4 bytes of the SHA-256 of every cell, after every step (g_dump, off in
// a deployment). scripts/linkability.py matches them across steps.
static bool g_dump = false;
static void dump_cells() {
    DES_LOG("[cells] %u", (unsigned)s_k);
    for (int i = 0; i < g_ncells[g_me]; ++i) {
        uint8_t h[32]; cr_sha256(&s_c[(size_t)i * CW], CELL_RAW, h);    // what can be matched: the ciphertext
        DES_LOG(" %02x%02x%02x%02x", h[0], h[1], h[2], h[3]);
    }
    DES_LOG("\n");
}
// The same test against a reader of the WHOLE memory (g_dump): just before a step
// it takes the cells, the stock and z, then it knows every event and tries to
// foresee the cells of the later steps, drawing the encryptions of zero that it
// did not find in the stock from its copy of z. Until it foresees none, or for
// 10 steps; then it reads again. The [reader] lines say how many cells it matched.
static bool r_on = false;
static uint32_t r_from = 0, r_zk_k = 0;
static uint8_t r_zk[32];
static std::vector<uint8_t> r_c;
static std::vector<Bundle> r_stock;
static void reader_read(uint32_t k) {
    if (r_on) return;
    r_on = true; r_from = k; r_c = s_c; r_stock = s_stock; r_zk_k = s_zk_k; memcpy(r_zk, s_zk, 32);
}
static void reader_step(uint32_t k, int e) {
    s_c.swap(r_c);                                  // the moves, on the reader's copy
    size_t z0 = 0; int ret = 0;
    if (e >= 0) for (int fi : my_factors()) if (in_alpha(g_F[fi], e) && ret == 0) ret = move_factor(fi, e, z0);
    s_c.swap(r_c);
    size_t base = (size_t)my_nrows() + (size_t)g_node_deficit[g_me];
    const Bundle* have = nullptr;
    for (const Bundle& b : r_stock) if (b.k == k && b.made == bundle_items()) have = &b;
    while (!have && r_zk_k < k) { cr_ratchet(r_zk); ++r_zk_k; }
    int same = 0;
    for (int i = 0; i < g_ncells[g_me] && ret == 0; ++i) {
        uint8_t z[CELL_RAW];
        if (g_dep.rerand) {
            if (have) memcpy(z, &have->z[(base + i) * CW], CELL_RAW);
            else ret = cr_enc_det(0, r_zk, "rr", k, (uint32_t)i, z);
            if (ret == 0) ret = cr_add_into(&r_c[(size_t)i * CW], z);
        }
        same += memcmp(&r_c[(size_t)i * CW], &s_c[(size_t)i * CW], CELL_RAW) == 0;
    }
    if (ret) { halt("the reader's test failed"); return; }
    DES_LOG("[reader] %u %u %d %d\n", (unsigned)r_from, (unsigned)k, same, g_ncells[g_me]);
    if (same == 0 || k + 1 >= r_from + 10) r_on = false;
}
static void rows_done() {
    g_in_step = false;
    if (g_dump) dump_cells();
    wipe_bundle(s_cur);
    record_step();
    if (s_k > 0) ++s_steps;
    if (s_k == 0) { s_phase = S_BOOT; return; }
    s_phase = S_IDLE;
    s_ready_sent = 0;
    if (s_steps && s_steps % 10 == 0) DES_LOG("[split] %u steps\n", (unsigned)s_steps);
}
// The next row of the step: the sum of the cells of the states that allow
// its event and of a fresh Enc_Y(0) from the bundle, and D = -k_j U, the sum
// of the W of those cells: a sum of points, no multiplication; sent at once.
static void row_one() {
    uint64_t t0 = des_micros();
    int r = s_rows[s_row_n];
    const Row& row = g_rows[r];
    const Factor& fa = g_F[row.f];
    std::vector<const uint8_t*> v;
    for (uint16_t q : row.q) v.push_back(&s_c[(size_t)(fa.off + q) * CW]);
    uint8_t* z = &s_cur.z[(size_t)s_rowpos[r] * CW];
    v.push_back(z);
    uint8_t* it = &s_decs[s_row_n * DECS_ITEM];
    uint16_t r16 = (uint16_t)r; memcpy(it, &r16, 2);
    int ret = cr_sum(v.data(), (int)v.size(), it + 2);
    if (ret == 0) ret = pts_sum(v.data(), (int)v.size(), CELL_RAW, it + 2 + CELL_RAW);   // D = Σ W = -k_j U
    EMU(EMU_ROW, (int)v.size(), t0);
#ifdef DES_TEST_CHEAT_STEP
    // A test of the audit only: the node adds an encryption of 1 to its first
    // row at one step, as a supervisor node that deviates would.
    if (ret == 0 && s_k == DES_TEST_CHEAT_STEP && s_row_n == 0) {
        uint8_t one[CELL_RAW];
        ret = cr_enc(1, one);
        if (ret == 0) ret = cr_add_into(it + 2, one);
        if (ret == 0) ret = cr_partial(it + 2, it + 2 + CELL_RAW);  // D of the altered sum
    }
#endif
    memset(z, 0, CW);                                              // used once
    if (ret) { halt("row failed"); return; }
    cr_sha256(it, DECS_ITEM, &s_hd[(size_t)32 * s_row_n]);
    send_row(s_row_n);
    ++s_row_n;
    s_row_us += des_micros() - t0;
    if (s_row_n == s_rows.size()) rows_done();
}
static void begin_rows(int e) {
    step_rows(g_me, s_k, e, s_rows);
    s_decs.assign(s_rows.size() * DECS_ITEM, 0);
    s_hd.assign((size_t)32 * s_rows.size(), 0);
    s_row_n = 0;
    s_phase = S_ROWS;
    if (s_rows.empty()) rows_done();
}

// STEP(k): the event, then the cells move, then the rows.
static void on_step(const Frame& f) {
    if (g_dump) reader_read(f.h()->seq);
    g_in_step = true;
    uint64_t t0 = des_micros();
    if (!take_bundle(f.h()->seq)) return;
    uint16_t x; memcpy(&x, f.p(), 2);
    uint16_t code = (uint16_t)(x ^ event_pad(DES_PLANT));
    cr_ratchet(g_evk[DES_PLANT]);
    if (code != EV_NONE && code >= EVENT_COUNT) { halt("an event that is no event: the keys differ"); return; }
    int e = code == EV_NONE ? -1 : (int)code;
    int ret = 0, adds = 0;
    size_t z0 = 0;
    if (e >= 0)
        for (int fi : my_factors()) if (in_alpha(g_F[fi], e) && ret == 0) {
            ret = move_factor(fi, e, z0);
            adds += g_moves[(size_t)fi * EVENT_COUNT + e].adds;
            ++s_moved;
        }
    // Constant work: the same point additions whatever the event (dummy ones on
    // (G, G), thrown away), and the unused encryptions of zero erased all the same.
    if (ret == 0 && g_dep.constwork) {
        uint8_t t[CELL_RAW];
        for (int a = adds; a < g_node_adds[g_me] && ret == 0; a += 2) {
            uint64_t t1 = des_micros();
            memcpy(t, g_dummy, CELL_RAW); ret = cr_add_into(t, g_dummy);
            if (ret == 0) { const uint8_t* w[2] = {g_dummy, g_dummy}; uint8_t o[PT_RAW]; ret = pts_sum(w, 2, 0, o); }
            EMU(EMU_MERGE, 2, t1);
        }
    }
    // Re-randomization: every cell gets a fresh encryption of zero, so that two
    // reads of the memory share no ciphertext and cannot be matched.
    if (ret == 0 && g_dep.rerand) {
        size_t base = (size_t)my_nrows() + (size_t)g_node_deficit[g_me];
        for (int i = 0; i < g_ncells[g_me] && ret == 0; ++i) {
            uint8_t* z = &s_cur.z[(base + i) * CW];
            uint64_t t1 = des_micros();
            ret = cr_add_into(&s_c[(size_t)i * CW], z);
            if (ret == 0) { const uint8_t* w[2] = {&s_c[(size_t)i * CW + CELL_RAW], z + CELL_RAW};
                            ret = pts_sum(w, 2, 0, &s_c[(size_t)i * CW + CELL_RAW]); }
            EMU(EMU_RR, 1, t1);
            memset(z, 0, CW);
        }
    }
    if (ret) { halt("new state failed"); return; }
    if (g_dump) reader_step(f.h()->seq, e);
    s_k = f.h()->seq; s_x = x;
    s_move_us += des_micros() - t0;
    begin_rows(e);
}

// The tables the node commits to: per factor, its number, the event it
// decides, its states, initial state, then per event its transitions and its
// row of the enablement matrix, little-endian.
static std::vector<uint8_t> tables_bytes() {
    std::vector<uint8_t> t;
    auto put = [&](const void* p, size_t n) { t.insert(t.end(), (const uint8_t*)p, (const uint8_t*)p + n); };
    uint32_t ne = EVENT_COUNT; put(&ne, 4); put(&g_ctrl, 8);
    for (int fi : my_factors()) {
        const Factor& f = g_F[fi];
        uint32_t id = (uint32_t)fi, n = (uint32_t)f.n; int32_t dc = f.decides;
        put(&id, 4); put(&dc, 4); put(&f.dmask, 8); put(&n, 4);
        for (int q = 0; q < f.n; ++q) { int8_t v = pm_i8(f.d->init, q); put(&v, 1); }
        for (int e = 0; e < EVENT_COUNT; ++e) {
            uint16_t c = (uint16_t)tcnt(f, e); put(&c, 2);
            for (int p = 0; p < tcnt(f, e); ++p) { int16_t a = (int16_t)tfrom(f, e, p), b = (int16_t)tto(f, e, p); put(&a, 2); put(&b, 2); }
            for (int q = 0; q < f.n; ++q) { int8_t v = pm_i8(f.d->enable, e * f.n + q); put(&v, 1); }
        }
    }
    return t;
}

static void sup_print_summary() {
    int st = 0; for (int f : my_factors()) st += g_F[f].n;
    DES_LOG("\n============================================\n");
    DES_LOG("  SPLIT — supervisor node %d (its key share and its controllers)\n", g_me);
    DES_LOG("============================================\n");
    DES_LOG("  factors     :");
    for (int f : my_factors()) DES_LOG(" %s (%d)", g_F[f].name, g_F[f].n);
    DES_LOG("; %d cells, %d rows per step, deficit %d, %d Enc(0) per step\n",
            st, my_nrows(), g_node_deficit[g_me], (int)bundle_items());
    DES_LOG("  steps       : %u; the controllers moved %u times; %u fresh Enc(0) for converging events\n",
            (unsigned)s_steps, (unsigned)s_moved, (unsigned)s_deficit_used);
    if (s_steps)
        DES_LOG("  per step    : moving the cells %.2f | rows %.1f  (ms)\n",
                s_move_us / 1000.0 / s_steps, s_row_us / 1000.0 / (s_steps + 1));
    DES_LOG("  boot        : initial state %.1f ms; stock of %u Enc(0) (%u steps) %.1f ms\n",
            s_init_us / 1000.0, (unsigned)s_items_boot, (unsigned)s_pool_target, s_pool_us / 1000.0);
    DES_LOG("  stock       : %u Enc(0) drawn between events (%.2f ms each), %u during a step\n",
            (unsigned)s_items_idle, s_items_idle ? s_items_idle_us / 1000.0 / s_items_idle : 0.0, (unsigned)s_items_step);
    DES_LOG("  frames      : %u sent, %u received, %u resent, %u NACKs sent, "
            "%u failed authentication\n", (unsigned)g_tx, (unsigned)g_rx,
            (unsigned)g_resent, (unsigned)g_nacks, (unsigned)g_auth_bad);
    DES_LOG("============================================\n");
}

// Every node's key is in: the initial state under the node's key, every cell
// from the seed, then the seed erased, the boot rows and the stock.
static void sup_start() {
    DES_LOG("[split] encrypting the initial state (%d cells)...\n", g_ncells[g_me]);
    uint64_t t0 = des_micros();
    s_boot_t0 = t0;
    for (int fi : my_factors()) {
        const Factor& f = g_F[fi];
        int q0 = initial(f);
        for (int q = 0; q < f.n; ++q) {
            uint8_t* cw = &s_c[(size_t)(f.off + q) * CW];
            if (cr_enc_det(q == q0, s_seed, "init", (uint32_t)fi, (uint32_t)q, cw) || cr_partial(cw, cw + CELL_RAW)) {
                halt("encryption failed"); return;
            }
            DES_YIELD();
        }
    }
    {
        const char* lab = "des_split zeros";
        mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), s_seed, 32, (const uint8_t*)lab, strlen(lab), s_zk);
    }
    s_zk_k = 0;
    memset(s_seed, 0, sizeof(s_seed));                             // the seed is gone
    s_init_us = des_micros() - t0;
    while (!g_halt && !ready_for(0)) stock_one(0);                  // the boot rows' Enc(0)
    if (!take_bundle(0)) return;
    DES_LOG("[split] encrypted in %.1f ms; boot rows\n", s_init_us / 1000.0);
    s_k = 0; s_x = (uint16_t)EV_BOOT;
    begin_rows(-1);
}

static void sup_handle(const Frame& f) {
    const SplitHdr* h = f.h();
    if (h->src != DES_PLANT) return;
    switch (h->type) {
    case T_STEP:
        if (s_phase == S_IDLE && h->seq == s_k + 1) on_step(f);
        else if (h->seq == s_k && s_k > 0 && (s_phase == S_ROWS || s_phase == S_IDLE)) {
            for (size_t i = 0; i < s_row_n; ++i) { send_row(i); ++g_resent; }   // the plant missed them
        }
        break;
    case T_NACK: {
        if (h->seq != s_k || f.p()[0] != T_DECS) return;
        for (size_t i = 0; i < s_row_n; ++i) if (nack_wants(f, (int)i)) { send_row(i); ++g_resent; }
        break;
    }
    case T_FIN:
        if (!g_done) { g_done = true; sup_print_summary(); }
        break;
    }
}

static void sup_setup() {
    // The audit: a secret seed for all of this node's randomness, and the
    // commitment SHA-256("des_split commit" || node || seed || tables), sent in KEY.
    cr_random_bytes(s_seed, sizeof(s_seed));
    {
        std::vector<uint8_t> t = tables_bytes();
        std::vector<uint8_t> m((const uint8_t*)"des_split commit", (const uint8_t*)"des_split commit" + 16);
        m.push_back((uint8_t)g_me);
        m.insert(m.end(), s_seed, s_seed + 32);
        m.insert(m.end(), t.begin(), t.end());
        cr_sha256(m.data(), m.size(), g_commit);
        mbedtls_platform_zeroize(m.data(), m.size());                  // it holds the seed
    }
    if (cr_keygen(s_seed, g_keys[g_me])) { halt("key generation failed"); return; }
    memcpy(g_keys[g_me] + KEY_MSG, g_commit, 32);
    if (cr_ephemeral(s_seed, g_keys[g_me] + KEY_MSG + 32)) { halt("ephemeral key failed"); return; }
    char seed[65]; hex_out(s_seed, 32, seed);
    // Printed for the prototype: in a deployment the seed would be handed to
    // the auditor only, and kept for as long as a run may be audited.
    DES_LOG("[audit] the opening of node %d, for the auditor only: seed %s\n", g_me, seed);
    mbedtls_platform_zeroize(seed, sizeof(seed));
    s_c.assign((size_t)g_ncells[g_me] * CW, 0);
    s_new.assign((size_t)g_ncells[g_me] * CW, 0);
    s_rowpos.assign(g_rows.size(), -1);
    for (int p = 0; p < my_nrows(); ++p) s_rowpos[g_node_rows[g_me][p]] = p;
    // With re-randomization the stock is what a reader of the memory could still
    // use: one step by default, so that two reads apart by more than it are unrelated.
    s_pool_target = g_dep.pool_steps ? g_dep.pool_steps : g_dep.rerand ? 1u : (uint32_t)total_steps();
}

static bool sup_loop() {                           // true if it did some work
    uint32_t now = des_millis();
    switch (s_phase) {
    case S_KEY:
        if (!g_keys_done && now - g_t_key > 500) send_key();
        return false;
    case S_ROWS:
        row_one();
        return true;
    case S_BOOT:                                    // the stock of the first steps, then READY(1)
        if (stock_wants()) { stock_one(0); return true; }
        s_pool_us = des_micros() - s_boot_t0 - s_init_us;
        s_phase = S_IDLE; s_ready_sent = 0;
        return true;
    case S_IDLE:
        if (ready_for(s_k + 1) && (s_ready_sent != s_k + 1 || now - s_t_ready > 1000)) {
            // READY, and the SIGN again in case it was lost: the plant needs both to go on
            send_simple(T_READY, DES_PLANT, s_k + 1);
            if (s_ready_sent == s_k + 1) send_simple(T_SIGN, DES_PLANT, s_k, s_sign, SIGN_PAY);
            s_ready_sent = s_k + 1; s_t_ready = now;
            return true;
        }
        if (stock_wants()) { stock_one(1); return true; }            // topped up between events
        if (s_k == (uint32_t)total_steps() && now - s_t_ready > 1000) {
            send_simple(T_SIGN, DES_PLANT, s_k, s_sign, SIGN_PAY); s_t_ready = now;
        }
        return false;
    }
    return false;
}

// =============================================================================
// 6. The entry points
// =============================================================================

static bool split_setup(const DesDeploy& dep) {
    g_dep = dep; g_me = dep.node; NN = dep.sup_nodes + 1;
    if (dep.sup_nodes < 1 || NN > DES_MAX_NODES || g_me < 0 || g_me >= NN) { halt("bad deployment: nodes"); return false; }
    if (!build_tables()) { halt("bad deployment: the family is not in the header, or a node holds no factor"); return false; }
    g_cfg = config_fingerprint();
    cr_init(g_me == DES_PLANT ? "des_split_plant" : "des_split_supervisor");
    g_epoch = cr_random32() | 1;
    if (cr_identity(NN)) { halt("the identity keys do not fit together: make the keys again"); return false; }
    for (int i = 0; i < DES_MAX_NODES; ++i) { g_have_key[i] = false; g_session[i] = false; g_epochs[i] = 0; }
    g_epochs[g_me] = g_epoch; g_have_key[g_me] = true; g_nkeys = 1;
    if (g_me == DES_PLANT) plant_setup(); else sup_setup();
    if (g_halt) return false;
    if (!cr_self_test()) { halt("self-test failed"); return false; }
    if (!DES_TRANSPORT_IMPL.begin()) { halt("network down"); return false; }
    int st = 0; for (const Factor& f : g_F) st += f.n;
    DES_LOG("[split] %s node %d of %d, epoch %08x, config %08x, P-%d: %s, %d factor(s), %d states, "
            "%d events, %d rows\n", g_me == DES_PLANT ? "PLANT" : "SUPERVISOR",
            g_me, NN, (unsigned)g_epoch, (unsigned)g_cfg, DES_CURVE, family_name(g_dep.family),
            (int)g_F.size(), st, EVENT_COUNT, (int)g_rows.size());
    if (g_me != DES_PLANT) {
        DES_LOG("[split] holds");
        for (int f : my_factors()) DES_LOG(" %s", g_F[f].name);
        DES_LOG(" (%d cells, %d rows, deficit %d)\n", g_ncells[g_me], my_nrows(), g_node_deficit[g_me]);
    }
    DES_LOG("[split] waiting for every node's key share...\n");
    send_key();
    return true;
}

static void split_loop() {
    int got = drain();
    bool work = !g_halt && !g_done && (g_me == DES_PLANT ? plant_loop() : sup_loop());
    if (!got && !work) des_idle();
}
