# 20261216-105827-fms-loc-8-chg

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **13.7 ms** (sd 9.9, 3.1 .. 39.0); first row at 3.0; zero tests 16.0; per event, records included, 14.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.51 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 380 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 102 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 102 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.03 / 5.4 | 1170 / 0 / 0 | 503 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 104 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 0.3 | 90 / 0 / 0 | 114 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.07 / 4.5 | 765 / 0 / 0 | 265 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 0.5 | 225 / 0 / 0 | 123 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.09 / 0.4 | 900 / 0 / 0 | 124 | 0 | 0 |

**OK**
