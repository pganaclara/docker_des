# 20261216-153329-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **8.5 ms** (sd 1.4, 6.0 .. 20.1); first row at 2.0; zero tests 8.6; per event, records included, 25.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.45 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 2011 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 16 | 1.53 / 3.4 | 336 / 15680 / 0 | 8018 | 6 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 16 | 1.97 / 1.7 | 336 / 15680 / 0 | 5012 | 3 | 0 |

**OK**
