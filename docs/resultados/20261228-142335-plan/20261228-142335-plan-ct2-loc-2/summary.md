# 20261228-142335-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **6.3 ms** (sd 1.0, 5.4 .. 11.6); first row at 1.6; zero tests 6.1; per event, records included, 21.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.05 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 16 | 1.21 / 2.8 | 32 / 15984 / 0 | 8010 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 16 | 1.60 / 1.4 | 32 / 15984 / 0 | 5007 | 0 | 0 |

**OK**
