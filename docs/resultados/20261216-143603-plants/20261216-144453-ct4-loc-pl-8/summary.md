# 20261216-144453-ct4-loc-pl-8

- problem `supervisor_data_cluster_tool_4.h`, family **LOC**, 17 factor(s), 11557 states, 47 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6030 decisions checked over 201 steps); 1608 signed records checked
- step: **174.1 ms** (sd 23.6, 114.6 .. 257.1); first row at 9.0; zero tests 62.3; per event, records included, 174.6 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 500 ms after the step that made it possible; 100 fired, 28 late (mean 8.1, max 90 ms); 7.1 s waiting, 42.0 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 6.55 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 47 tested | — | 0 | — | — | 1645 | 0 | 0 |
| 1 | LR10 LR12 R1 | 1660 | 11 | 0 | 11 | 0.09 / 170.9 | 2211 / 0 / 0 | 2630 | 11 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 4.3 | 603 / 0 / 0 | 1028 | 3 | 0 |
| 3 | LR23 R2 | 1664 | 9 | 0 | 9 | 0.09 / 79.8 | 1809 / 0 / 0 | 2217 | 0 | 0 |
| 4 | LC24 C2 | 1656 | 3 | 0 | 3 | 0.08 / 69.2 | 603 / 0 / 0 | 1019 | 0 | 0 |
| 5 | LR35 R3 | 1658 | 9 | 0 | 9 | 0.10 / 88.8 | 1809 / 0 / 0 | 2220 | 0 | 0 |
| 6 | LC36 C3 | 1596 | 3 | 0 | 3 | 0.10 / 68.8 | 603 / 0 / 0 | 1017 | 0 | 0 |
| 7 | LR47 R4 | 1660 | 6 | 0 | 6 | 0.08 / 87.3 | 1206 / 0 / 0 | 1623 | 6 | 0 |
| 8 | LC48 C4 | 1658 | 3 | 0 | 3 | 0.08 / 54.1 | 603 / 0 / 0 | 1020 | 3 | 0 |

**OK**
