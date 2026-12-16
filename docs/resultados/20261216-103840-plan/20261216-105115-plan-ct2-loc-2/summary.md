# 20261216-105115-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **7.1 ms** (sd 1.1, 5.3 .. 13.5); first row at 1.9; zero tests 7.2; per event, records included, 22.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.39 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 15 | 1.45 / 2.5 | 315 / 14700 / 0 | 7009 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 13 | 1.47 / 1.5 | 273 / 12740 / 0 | 5007 | 0 | 0 |

**OK**
