# 20261228-142030-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **883.0 ms** (sd 1053.8, 43.9 .. 4664.4); first row at 7.1; zero tests 8.5; per event, records included, 1463.2 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.93 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 216 | 18 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 2.71 / 4.0 | 56 / 1204 / 0 | 479 | 28 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 34.03 / 7.5 | 568 / 12212 / 0 | 371 | 14 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 37.31 / 6.8 | 616 / 13244 / 0 | 312 | 12 | 0 |

**OK**
