# 20261202-105557-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **11.4 ms** (sd 1.3, 9.5 .. 14.8); first row at 2.5; zero tests 8.6; per event, records included, 14.6 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.77 s here; ESP32-S3 estimate 311.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 147 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 24 | 2.22 / 5.0 | 1080 / 0 / 0 | 278 | 4 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 30 | 2.82 / 5.0 | 1350 / 0 / 0 | 273 | 0 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 9 | 0.69 / 3.7 | 405 / 0 / 0 | 232 | 3 | 0 |

**OK**
