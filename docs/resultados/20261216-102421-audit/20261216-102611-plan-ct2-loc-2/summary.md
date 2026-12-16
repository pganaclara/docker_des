# 20261216-102611-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **8.8 ms** (sd 1.3, 5.8 .. 22.1); first row at 2.4; zero tests 9.0; per event, records included, 29.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.53 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 15 | 1.87 / 2.8 | 315 / 14700 / 0 | 7009 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 13 | 1.86 / 1.8 | 273 / 12740 / 0 | 5007 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 1001 of 1001 steps entirely, 1001 records, 0 deviations, 0 gaps; node 2: 1001 of 1001 steps entirely, 1001 records, 0 deviations, 0 gaps

**OK**
