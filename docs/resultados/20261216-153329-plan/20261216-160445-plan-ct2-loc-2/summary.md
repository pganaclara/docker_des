# 20261216-160445-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **10.3 ms** (sd 2.5, 6.4 .. 45.5); first row at 2.5; zero tests 10.4; per event, records included, 32.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.56 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 16 | 1.88 / 3.9 | 336 / 15680 / 0 | 8010 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 16 | 2.46 / 2.2 | 336 / 15680 / 0 | 5007 | 0 | 0 |

**OK**
