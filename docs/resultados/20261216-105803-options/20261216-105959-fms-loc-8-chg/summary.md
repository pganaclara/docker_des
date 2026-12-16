# 20261216-105959-fms-loc-8-chg

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **13.8 ms** (sd 10.5, 3.3 .. 41.9); first row at 2.7; zero tests 16.5; per event, records included, 14.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.64 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 385 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 102 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 104 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.04 / 6.1 | 1170 / 0 / 0 | 525 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 107 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 0.2 | 90 / 0 / 0 | 116 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.09 / 4.7 | 765 / 0 / 0 | 275 | 9 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 0.4 | 225 / 0 / 0 | 125 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.08 / 0.4 | 900 / 0 / 0 | 126 | 1 | 0 |

**OK**
