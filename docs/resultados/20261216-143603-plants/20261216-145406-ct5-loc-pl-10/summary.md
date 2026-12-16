# 20261216-145406-ct5-loc-pl-10

- problem `supervisor_data_cluster_tool_5.h`, family **LOC**, 21 factor(s), 152990 states, 59 rows; the plant and 10 supervisor node(s); P-256; local events
- planner: 100 steps; decisions **PASS** (3838 decisions checked over 101 steps); 1010 signed records checked
- step: **2198.5 ms** (sd 215.5, 1688.1 .. 2826.1); first row at 12.6; zero tests 95.0; per event, records included, 2199.2 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 5000 ms after the step that made it possible; 49 fired, 14 late (mean 62.1, max 505 ms); 24.5 s waiting, 244.4 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 56.86 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 59 tested | — | 0 | — | — | 1820 | 0 | 0 |
| 1 | LR10 LR12 R1 | 17003 | 11 | 0 | 11 | 1.44 / 2196.4 | 1111 / 0 / 0 | 1744 | 357 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 5.5 | 303 / 0 / 0 | 1160 | 3 | 0 |
| 3 | LR23 R2 | 16999 | 9 | 0 | 9 | 1.78 / 1194.5 | 909 / 0 / 0 | 1356 | 46 | 0 |
| 4 | LC24 C2 | 16998 | 3 | 0 | 3 | 2.02 / 988.2 | 303 / 0 / 0 | 758 | 1 | 0 |
| 5 | LR35 R3 | 16996 | 9 | 0 | 9 | 1.86 / 1204.2 | 909 / 0 / 0 | 1416 | 94 | 0 |
| 6 | LC36 C3 | 16998 | 3 | 0 | 3 | 2.02 / 967.3 | 303 / 0 / 0 | 896 | 0 | 0 |
| 7 | LR47 R4 | 16999 | 9 | 0 | 9 | 1.56 / 1147.2 | 909 / 0 / 0 | 1362 | 26 | 0 |
| 8 | LC48 C4 | 16997 | 3 | 0 | 3 | 1.56 / 872.0 | 303 / 0 / 0 | 884 | 1 | 0 |
| 9 | LR59 R5 | 16998 | 6 | 0 | 6 | 1.38 / 1136.3 | 606 / 0 / 0 | 1095 | 74 | 0 |
| 10 | LC510 C5 | 16997 | 3 | 0 | 3 | 1.58 / 681.4 | 303 / 0 / 0 | 806 | 1 | 0 |

**OK**
