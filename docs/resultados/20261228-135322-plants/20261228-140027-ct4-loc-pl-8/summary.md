# 20261228-140027-ct4-loc-pl-8

- problem `supervisor_data_cluster_tool_4.h`, family **LOC**, 17 factor(s), 11557 states, 47 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6030 decisions checked over 201 steps); 1608 signed records checked
- step: **154.3 ms** (sd 20.2, 118.6 .. 208.4); first row at 9.0; zero tests 55.2; per event, records included, 154.6 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 500 ms after the step that made it possible; 99 fired, 26 late (mean 7.7, max 112 ms); 6.0 s waiting, 36.9 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 6.12 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 47 tested | — | 0 | — | — | 1660 | 0 | 0 |
| 1 | LR10 LR12 R1 | 1660 | 11 | 0 | 11 | 0.08 / 151.8 | 2211 / 0 / 0 | 2621 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 4.0 | 603 / 0 / 0 | 1026 | 0 | 0 |
| 3 | LR23 R2 | 1664 | 9 | 0 | 9 | 0.08 / 67.9 | 1809 / 0 / 0 | 2218 | 0 | 0 |
| 4 | LC24 C2 | 1656 | 3 | 0 | 3 | 0.11 / 59.5 | 603 / 0 / 0 | 1017 | 0 | 0 |
| 5 | LR35 R3 | 1658 | 9 | 0 | 9 | 0.16 / 82.9 | 1809 / 0 / 0 | 2223 | 0 | 0 |
| 6 | LC36 C3 | 1596 | 3 | 0 | 3 | 0.07 / 66.1 | 603 / 0 / 0 | 1016 | 0 | 0 |
| 7 | LR47 R4 | 1660 | 6 | 0 | 6 | 0.09 / 80.8 | 1206 / 0 / 0 | 1619 | 0 | 0 |
| 8 | LC48 C4 | 1658 | 3 | 0 | 3 | 0.08 / 51.6 | 603 / 0 / 0 | 1015 | 0 | 0 |

**OK**
