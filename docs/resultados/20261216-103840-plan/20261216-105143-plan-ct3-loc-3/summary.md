# 20261216-105143-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **21.9 ms** (sd 2.6, 15.5 .. 31.7); first row at 3.0; zero tests 12.9; per event, records included, 127.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.49 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 3015 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 2.52 / 4.8 | 483 / 22540 / 0 | 8020 | 6 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 11.24 / 3.9 | 1680 / 78400 / 0 | 6008 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 12.99 / 4.2 | 1953 / 91140 / 0 | 5012 | 3 | 0 |

**OK**
