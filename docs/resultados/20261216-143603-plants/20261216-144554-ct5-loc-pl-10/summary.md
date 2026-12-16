# 20261216-144554-ct5-loc-pl-10

- problem `supervisor_data_cluster_tool_5.h`, family **LOC**, 21 factor(s), 152990 states, 59 rows; the plant and 10 supervisor node(s); P-256; local events
- planner: 100 steps; decisions **PASS** (3838 decisions checked over 101 steps); 1010 signed records checked
- step: **2147.1 ms** (sd 252.2, 1652.3 .. 2837.6); first row at 12.1; zero tests 89.7; per event, records included, 2147.8 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 5000 ms after the step that made it possible; 49 fired, 15 late (mean 83.0, max 474 ms); 28.1 s waiting, 242.8 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 38.24 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 59 tested | — | 0 | — | — | 1895 | 0 | 0 |
| 1 | LR10 LR12 R1 | 17003 | 11 | 0 | 11 | 1.55 / 2143.8 | 1111 / 0 / 0 | 1639 | 214 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 4.7 | 303 / 0 / 0 | 1103 | 0 | 0 |
| 3 | LR23 R2 | 16999 | 9 | 0 | 9 | 1.79 / 1096.5 | 909 / 0 / 0 | 1392 | 42 | 0 |
| 4 | LC24 C2 | 16998 | 3 | 0 | 3 | 2.01 / 959.4 | 303 / 0 / 0 | 796 | 0 | 0 |
| 5 | LR35 R3 | 16996 | 9 | 0 | 9 | 1.93 / 1149.2 | 909 / 0 / 0 | 1418 | 27 | 0 |
| 6 | LC36 C3 | 16998 | 3 | 0 | 3 | 1.72 / 886.0 | 303 / 0 / 0 | 798 | 1 | 0 |
| 7 | LR47 R4 | 16999 | 9 | 0 | 9 | 1.57 / 1075.1 | 909 / 0 / 0 | 1435 | 9 | 0 |
| 8 | LC48 C4 | 16997 | 3 | 0 | 3 | 1.55 / 834.4 | 303 / 0 / 0 | 871 | 0 | 0 |
| 9 | LR59 R5 | 16998 | 6 | 0 | 6 | 1.45 / 1058.5 | 606 / 0 / 0 | 1185 | 60 | 0 |
| 10 | LC510 C5 | 16997 | 3 | 0 | 3 | 1.33 / 609.3 | 303 / 0 / 0 | 850 | 0 | 0 |

**OK**
