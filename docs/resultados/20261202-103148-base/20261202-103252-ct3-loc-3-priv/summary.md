# 20261202-103252-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **12.2 ms** (sd 1.7, 10.0 .. 15.2); first row at 2.4; zero tests 9.5; per event, records included, 15.5 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.71 s here; ESP32-S3 estimate 311.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 24 | 2.36 / 5.0 | 1080 / 0 / 0 | 272 | 0 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 30 | 2.86 / 5.0 | 1350 / 0 / 0 | 273 | 0 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 9 | 0.63 / 3.5 | 405 / 0 / 0 | 227 | 0 | 0 |

**OK**
