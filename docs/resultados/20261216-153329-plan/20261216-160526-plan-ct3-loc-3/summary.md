# 20261216-160526-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **72.1 ms** (sd 8.7, 47.4 .. 119.9); first row at 4.8; zero tests 15.6; per event, records included, 521.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 9.62 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 3014 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 4.22 / 6.2 | 588 / 27440 / 0 | 8027 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 51.13 / 11.2 | 5964 / 278320 / 0 | 6008 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 53.92 / 9.8 | 6468 / 301840 / 0 | 5012 | 3 | 0 |

**OK**
