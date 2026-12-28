# 20261228-144857-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **45.4 ms** (sd 1.8, 42.6 .. 61.0); first row at 3.1; zero tests 9.0; per event, records included, 350.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.93 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 3013 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 2.68 / 4.1 | 56 / 27972 / 0 | 8018 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 33.79 / 7.4 | 568 / 283716 / 0 | 6009 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 36.81 / 6.7 | 616 / 307692 / 0 | 5007 | 0 | 0 |

**OK**
