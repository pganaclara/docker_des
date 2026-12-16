# 20261216-145255-ct4-loc-pl-8

- problem `supervisor_data_cluster_tool_4.h`, family **LOC**, 17 factor(s), 11557 states, 47 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6030 decisions checked over 201 steps); 1608 signed records checked
- step: **221.0 ms** (sd 30.4, 152.6 .. 325.6); first row at 9.0; zero tests 83.6; per event, records included, 221.7 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 500 ms after the step that made it possible; 100 fired, 29 late (mean 7.2, max 104 ms); 5.2 s waiting, 49.5 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 9.51 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 47 tested | — | 0 | — | — | 1668 | 0 | 0 |
| 1 | LR10 LR12 R1 | 1660 | 11 | 0 | 11 | 0.11 / 216.3 | 2211 / 0 / 0 | 2619 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 4.6 | 603 / 0 / 0 | 1032 | 0 | 0 |
| 3 | LR23 R2 | 1664 | 9 | 0 | 9 | 0.10 / 103.8 | 1809 / 0 / 0 | 2219 | 0 | 0 |
| 4 | LC24 C2 | 1656 | 3 | 0 | 3 | 0.18 / 86.3 | 603 / 0 / 0 | 1019 | 0 | 0 |
| 5 | LR35 R3 | 1658 | 9 | 0 | 9 | 0.15 / 113.4 | 1809 / 0 / 0 | 2223 | 0 | 0 |
| 6 | LC36 C3 | 1596 | 3 | 0 | 3 | 0.11 / 88.7 | 603 / 0 / 0 | 1017 | 0 | 0 |
| 7 | LR47 R4 | 1660 | 6 | 0 | 6 | 0.16 / 113.2 | 1206 / 0 / 0 | 1618 | 0 | 0 |
| 8 | LC48 C4 | 1658 | 3 | 0 | 3 | 0.09 / 68.0 | 603 / 0 / 0 | 1019 | 0 | 0 |

**OK**
