# 20261216-103912-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **25.7 ms** (sd 3.8, 16.4 .. 45.3); first row at 3.6; zero tests 15.9; per event, records included, 153.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.17 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 3012 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 3.01 / 5.4 | 483 / 22540 / 0 | 8013 | 0 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 13.34 / 4.6 | 1680 / 78400 / 0 | 6014 | 4 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 15.23 / 4.9 | 1953 / 91140 / 0 | 5007 | 0 | 0 |

**OK**
