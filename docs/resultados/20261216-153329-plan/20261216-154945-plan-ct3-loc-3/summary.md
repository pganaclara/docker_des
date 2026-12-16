# 20261216-154945-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **57.1 ms** (sd 6.6, 42.1 .. 91.2); first row at 3.9; zero tests 12.7; per event, records included, 420.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 7.80 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 3013 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.38 / 5.1 | 588 / 27440 / 0 | 8023 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 41.37 / 9.3 | 5964 / 278320 / 0 | 6008 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 44.08 / 8.1 | 6468 / 301840 / 0 | 5007 | 0 | 0 |

**OK**
