# 20261228-140747-ct5-loc-pl-10

- problem `supervisor_data_cluster_tool_5.h`, family **LOC**, 21 factor(s), 152990 states, 59 rows; the plant and 10 supervisor node(s); P-256; local events
- planner: 100 steps; decisions **PASS** (3838 decisions checked over 101 steps); 1010 signed records checked
- step: **1576.3 ms** (sd 89.4, 1398.6 .. 1959.4); first row at 13.7; zero tests 60.5; per event, records included, 1576.7 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 5000 ms after the step that made it possible; 49 fired, 14 late (mean 38.9, max 302 ms); 23.7 s waiting, 181.3 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 30.94 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 59 tested | — | 0 | — | — | 1608 | 0 | 0 |
| 1 | LR10 LR12 R1 | 17003 | 11 | 0 | 11 | 1.10 / 1580.9 | 1111 / 0 / 0 | 1567 | 182 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 3.9 | 303 / 0 / 0 | 895 | 0 | 0 |
| 3 | LR23 R2 | 16999 | 9 | 0 | 9 | 1.34 / 819.7 | 909 / 0 / 0 | 1248 | 8 | 0 |
| 4 | LC24 C2 | 16998 | 3 | 0 | 3 | 1.62 / 694.8 | 303 / 0 / 0 | 649 | 1 | 0 |
| 5 | LR35 R3 | 16996 | 9 | 0 | 9 | 1.90 / 863.9 | 909 / 0 / 0 | 1239 | 3 | 0 |
| 6 | LC36 C3 | 16998 | 3 | 0 | 3 | 1.73 / 704.3 | 303 / 0 / 0 | 661 | 0 | 0 |
| 7 | LR47 R4 | 16999 | 9 | 0 | 9 | 1.67 / 835.6 | 909 / 0 / 0 | 1226 | 1 | 0 |
| 8 | LC48 C4 | 16997 | 3 | 0 | 3 | 1.30 / 639.3 | 303 / 0 / 0 | 695 | 0 | 0 |
| 9 | LR59 R5 | 16998 | 6 | 0 | 6 | 1.38 / 810.9 | 606 / 0 / 0 | 940 | 13 | 0 |
| 10 | LC510 C5 | 16997 | 3 | 0 | 3 | 1.06 / 482.1 | 303 / 0 / 0 | 755 | 0 | 0 |

**OK**
