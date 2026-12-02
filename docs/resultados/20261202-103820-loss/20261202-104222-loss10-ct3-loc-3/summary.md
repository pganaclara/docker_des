# 20261202-104222-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **696.5 ms** (sd 769.2, 10.7 .. 2377.8); first row at 2.9; zero tests 10.1; per event, records included, 1035.2 ms
- emulation: none (this machine); 10 % of the frames dropped
- boot of the supervisor nodes (initial state and stock): 1.16 s here; ESP32-S3 estimate 311.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 209 | 13 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 24 | 2.39 / 5.2 | 1080 / 0 / 0 | 361 | 12 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 30 | 3.18 / 5.8 | 1350 / 0 / 0 | 360 | 27 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 9 | 0.70 / 3.9 | 405 / 0 / 0 | 320 | 14 | 0 |

**OK**
