# 20261228-135502-ct5-loc-pl-10

- problem `supervisor_data_cluster_tool_5.h`, family **LOC**, 21 factor(s), 152990 states, 59 rows; the plant and 10 supervisor node(s); P-256; local events
- planner: 100 steps; decisions **PASS** (3838 decisions checked over 101 steps); 1010 signed records checked
- step: **1535.2 ms** (sd 92.8, 1286.2 .. 2003.9); first row at 12.6; zero tests 59.3; per event, records included, 1535.6 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 5000 ms after the step that made it possible; 49 fired, 16 late (mean 59.0, max 644 ms); 25.9 s waiting, 179.5 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 34.88 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 59 tested | — | 0 | — | — | 1620 | 0 | 0 |
| 1 | LR10 LR12 R1 | 17003 | 11 | 0 | 11 | 1.09 / 1548.2 | 1111 / 0 / 0 | 1597 | 187 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 3.7 | 303 / 0 / 0 | 909 | 0 | 0 |
| 3 | LR23 R2 | 16999 | 9 | 0 | 9 | 1.29 / 809.8 | 909 / 0 / 0 | 1262 | 1 | 0 |
| 4 | LC24 C2 | 16998 | 3 | 0 | 3 | 1.79 / 693.5 | 303 / 0 / 0 | 676 | 0 | 0 |
| 5 | LR35 R3 | 16996 | 9 | 0 | 9 | 1.56 / 851.9 | 909 / 0 / 0 | 1246 | 1 | 0 |
| 6 | LC36 C3 | 16998 | 3 | 0 | 3 | 1.99 / 680.5 | 303 / 0 / 0 | 673 | 1 | 0 |
| 7 | LR47 R4 | 16999 | 9 | 0 | 9 | 1.54 / 825.6 | 909 / 0 / 0 | 1242 | 0 | 0 |
| 8 | LC48 C4 | 16997 | 3 | 0 | 3 | 1.54 / 625.8 | 303 / 0 / 0 | 681 | 1 | 0 |
| 9 | LR59 R5 | 16998 | 6 | 0 | 6 | 1.16 / 807.1 | 606 / 0 / 0 | 960 | 14 | 0 |
| 10 | LC510 C5 | 16997 | 3 | 0 | 3 | 0.99 / 475.2 | 303 / 0 / 0 | 774 | 0 | 0 |

**OK**
