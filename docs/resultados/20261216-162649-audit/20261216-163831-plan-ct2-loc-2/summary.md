# 20261216-163831-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **7.8 ms** (sd 1.2, 5.7 .. 14.4); first row at 1.9; zero tests 7.8; per event, records included, 23.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.41 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 16 | 1.44 / 3.2 | 336 / 15680 / 0 | 8010 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 16 | 1.85 / 1.6 | 336 / 15680 / 0 | 5007 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 1001 of 1001 steps entirely, 1001 records, 0 deviations, 0 gaps; node 2: 1001 of 1001 steps entirely, 1001 records, 0 deviations, 0 gaps

**OK**
