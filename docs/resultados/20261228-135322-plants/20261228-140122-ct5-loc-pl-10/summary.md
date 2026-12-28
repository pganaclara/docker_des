# 20261228-140122-ct5-loc-pl-10

- problem `supervisor_data_cluster_tool_5.h`, family **LOC**, 21 factor(s), 152990 states, 59 rows; the plant and 10 supervisor node(s); P-256; local events
- planner: 100 steps; decisions **PASS** (3838 decisions checked over 101 steps); 1010 signed records checked
- step: **1634.5 ms** (sd 97.1, 1386.7 .. 1943.6); first row at 12.4; zero tests 61.8; per event, records included, 1634.9 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 5000 ms after the step that made it possible; 50 fired, 17 late (mean 51.5, max 421 ms); 25.3 s waiting, 188.8 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 35.10 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 59 tested | — | 0 | — | — | 1683 | 0 | 0 |
| 1 | LR10 LR12 R1 | 17003 | 11 | 0 | 11 | 1.22 / 1626.7 | 1111 / 0 / 0 | 1651 | 198 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 3.7 | 303 / 0 / 0 | 928 | 0 | 0 |
| 3 | LR23 R2 | 16999 | 9 | 0 | 9 | 1.30 / 842.3 | 909 / 0 / 0 | 1248 | 13 | 0 |
| 4 | LC24 C2 | 16998 | 3 | 0 | 3 | 1.87 / 721.5 | 303 / 0 / 0 | 656 | 0 | 0 |
| 5 | LR35 R3 | 16996 | 9 | 0 | 9 | 1.70 / 862.6 | 909 / 0 / 0 | 1276 | 5 | 0 |
| 6 | LC36 C3 | 16998 | 3 | 0 | 3 | 1.86 / 677.9 | 303 / 0 / 0 | 687 | 1 | 0 |
| 7 | LR47 R4 | 16999 | 9 | 0 | 9 | 1.76 / 826.6 | 909 / 0 / 0 | 1223 | 0 | 0 |
| 8 | LC48 C4 | 16997 | 3 | 0 | 3 | 1.52 / 637.1 | 303 / 0 / 0 | 764 | 0 | 0 |
| 9 | LR59 R5 | 16998 | 6 | 0 | 6 | 1.17 / 817.2 | 606 / 0 / 0 | 942 | 19 | 0 |
| 10 | LC510 C5 | 16997 | 3 | 0 | 3 | 1.05 / 487.1 | 303 / 0 / 0 | 778 | 1 | 0 |

**OK**
