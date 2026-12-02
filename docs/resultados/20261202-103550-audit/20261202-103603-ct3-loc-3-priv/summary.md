# 20261202-103603-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **13.7 ms** (sd 2.1, 10.4 .. 16.9); first row at 2.6; zero tests 10.6; per event, records included, 17.6 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.84 s here; ESP32-S3 estimate 311.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 24 | 2.24 / 5.3 | 1080 / 0 / 0 | 273 | 0 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 30 | 3.00 / 5.3 | 1350 / 0 / 0 | 278 | 4 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 9 | 0.69 / 3.7 | 405 / 0 / 0 | 232 | 3 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
