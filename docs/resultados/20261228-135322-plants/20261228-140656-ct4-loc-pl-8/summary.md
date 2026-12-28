# 20261228-140656-ct4-loc-pl-8

- problem `supervisor_data_cluster_tool_4.h`, family **LOC**, 17 factor(s), 11557 states, 47 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6030 decisions checked over 201 steps); 1608 signed records checked
- step: **142.0 ms** (sd 17.4, 118.8 .. 196.9); first row at 8.5; zero tests 48.5; per event, records included, 142.4 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 500 ms after the step that made it possible; 99 fired, 32 late (mean 9.5, max 60 ms); 6.0 s waiting, 34.5 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 5.77 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 47 tested | — | 0 | — | — | 1653 | 0 | 0 |
| 1 | LR10 LR12 R1 | 1660 | 11 | 0 | 11 | 0.08 / 139.6 | 2211 / 0 / 0 | 2619 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 3.4 | 603 / 0 / 0 | 1024 | 0 | 0 |
| 3 | LR23 R2 | 1664 | 9 | 0 | 9 | 0.08 / 62.3 | 1809 / 0 / 0 | 2220 | 0 | 0 |
| 4 | LC24 C2 | 1656 | 3 | 0 | 3 | 0.07 / 56.9 | 603 / 0 / 0 | 1017 | 0 | 0 |
| 5 | LR35 R3 | 1658 | 9 | 0 | 9 | 0.08 / 76.4 | 1809 / 0 / 0 | 2220 | 0 | 0 |
| 6 | LC36 C3 | 1596 | 3 | 0 | 3 | 0.12 / 61.5 | 603 / 0 / 0 | 1015 | 0 | 0 |
| 7 | LR47 R4 | 1660 | 6 | 0 | 6 | 0.07 / 74.9 | 1206 / 0 / 0 | 1615 | 0 | 0 |
| 8 | LC48 C4 | 1658 | 3 | 0 | 3 | 0.07 / 48.1 | 603 / 0 / 0 | 1019 | 0 | 0 |

**OK**
