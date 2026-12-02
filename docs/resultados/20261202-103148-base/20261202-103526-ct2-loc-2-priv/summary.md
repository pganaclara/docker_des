# 20261202-103526-ct2-loc-2-priv

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **8.5 ms** (sd 0.9, 7.1 .. 10.0); first row at 2.1; zero tests 6.2; per event, records included, 11.0 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.28 s here; ESP32-S3 estimate 87.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 67 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 13 | 1.06 / 5.1 | 377 / 0 / 0 | 182 | 4 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 9 | 0.72 / 3.8 | 261 / 0 / 0 | 152 | 3 | 0 |

**OK**
