# 20261216-143804-ct5-loc-pl-10

- problem `supervisor_data_cluster_tool_5.h`, family **LOC**, 21 factor(s), 152990 states, 59 rows; the plant and 10 supervisor node(s); P-256; local events
- planner: 100 steps; decisions **PASS** (3838 decisions checked over 101 steps); 1010 signed records checked
- step: **2150.0 ms** (sd 251.9, 1672.8 .. 3158.4); first row at 12.4; zero tests 97.6; per event, records included, 2150.8 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 5000 ms after the step that made it possible; 50 fired, 14 late (mean 36.4, max 292 ms); 29.8 s waiting, 244.9 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 42.24 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 59 tested | — | 0 | — | — | 1945 | 0 | 0 |
| 1 | LR10 LR12 R1 | 17003 | 11 | 0 | 11 | 1.41 / 2147.0 | 1111 / 0 / 0 | 1605 | 215 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 6.5 | 303 / 0 / 0 | 1050 | 0 | 0 |
| 3 | LR23 R2 | 16999 | 9 | 0 | 9 | 1.99 / 1169.2 | 909 / 0 / 0 | 1425 | 58 | 0 |
| 4 | LC24 C2 | 16998 | 3 | 0 | 3 | 1.79 / 949.9 | 303 / 0 / 0 | 781 | 1 | 0 |
| 5 | LR35 R3 | 16996 | 9 | 0 | 9 | 1.90 / 1181.2 | 909 / 0 / 0 | 1350 | 44 | 0 |
| 6 | LC36 C3 | 16998 | 3 | 0 | 3 | 2.05 / 934.9 | 303 / 0 / 0 | 787 | 0 | 0 |
| 7 | LR47 R4 | 16999 | 9 | 0 | 9 | 2.04 / 1104.4 | 909 / 0 / 0 | 1401 | 15 | 0 |
| 8 | LC48 C4 | 16997 | 3 | 0 | 3 | 1.43 / 864.6 | 303 / 0 / 0 | 858 | 1 | 0 |
| 9 | LR59 R5 | 16998 | 6 | 0 | 6 | 1.33 / 1123.0 | 606 / 0 / 0 | 1118 | 68 | 0 |
| 10 | LC510 C5 | 16997 | 3 | 0 | 3 | 1.34 / 648.5 | 303 / 0 / 0 | 815 | 0 | 0 |

**OK**
