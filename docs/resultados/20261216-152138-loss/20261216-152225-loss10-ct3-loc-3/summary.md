# 20261216-152225-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **884.9 ms** (sd 1099.0, 49.5 .. 6032.0); first row at 11.2; zero tests 10.5; per event, records included, 1253.8 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 16.63 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 235 | 21 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.25 / 4.7 | 1260 / 0 / 0 | 513 | 30 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 40.19 / 8.9 | 12780 / 0 / 0 | 366 | 18 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 43.86 / 7.8 | 13860 / 0 / 0 | 316 | 18 | 0 |

**OK**
