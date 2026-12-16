# 20261216-153403-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **62.2 ms** (sd 9.5, 43.1 .. 111.3); first row at 4.2; zero tests 13.5; per event, records included, 456.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 8.14 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 3015 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.66 / 5.4 | 588 / 27440 / 0 | 8031 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 44.71 / 10.0 | 5964 / 278320 / 0 | 6010 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 47.75 / 8.7 | 6468 / 301840 / 0 | 5008 | 0 | 0 |

**OK**
