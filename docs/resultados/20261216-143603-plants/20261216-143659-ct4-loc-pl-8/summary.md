# 20261216-143659-ct4-loc-pl-8

- problem `supervisor_data_cluster_tool_4.h`, family **LOC**, 17 factor(s), 11557 states, 47 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6030 decisions checked over 201 steps); 1608 signed records checked
- step: **189.1 ms** (sd 34.9, 123.8 .. 339.1); first row at 7.9; zero tests 69.4; per event, records included, 189.7 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 500 ms after the step that made it possible; 100 fired, 25 late (mean 7.7, max 87 ms); 7.8 s waiting, 45.7 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 6.81 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 47 tested | — | 0 | — | — | 1657 | 0 | 0 |
| 1 | LR10 LR12 R1 | 1660 | 11 | 0 | 11 | 0.09 / 185.6 | 2211 / 0 / 0 | 2620 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 4.4 | 603 / 0 / 0 | 1027 | 0 | 0 |
| 3 | LR23 R2 | 1664 | 9 | 0 | 9 | 0.12 / 89.1 | 1809 / 0 / 0 | 2220 | 0 | 0 |
| 4 | LC24 C2 | 1656 | 3 | 0 | 3 | 0.12 / 74.8 | 603 / 0 / 0 | 1017 | 0 | 0 |
| 5 | LR35 R3 | 1658 | 9 | 0 | 9 | 0.13 / 97.5 | 1809 / 0 / 0 | 2217 | 0 | 0 |
| 6 | LC36 C3 | 1596 | 3 | 0 | 3 | 0.08 / 76.7 | 603 / 0 / 0 | 1017 | 0 | 0 |
| 7 | LR47 R4 | 1660 | 6 | 0 | 6 | 0.08 / 95.9 | 1206 / 0 / 0 | 1617 | 0 | 0 |
| 8 | LC48 C4 | 1658 | 3 | 0 | 3 | 0.10 / 58.0 | 603 / 0 / 0 | 1017 | 0 | 0 |

**OK**
