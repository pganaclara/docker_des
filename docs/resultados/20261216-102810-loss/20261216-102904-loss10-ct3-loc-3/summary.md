# 20261216-102904-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **630.2 ms** (sd 844.8, 17.5 .. 3430.4); first row at 3.6; zero tests 11.8; per event, records included, 944.5 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 5.75 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 212 | 14 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 2.86 / 4.7 | 1035 / 0 / 0 | 463 | 29 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 11.86 / 3.9 | 3600 / 0 / 0 | 340 | 13 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 15.24 / 4.5 | 4185 / 0 / 0 | 291 | 17 | 0 |

**OK**
