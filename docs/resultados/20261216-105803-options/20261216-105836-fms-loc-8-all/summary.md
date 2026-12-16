# 20261216-105836-fms-loc-8-all

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **35.0 ms** (sd 15.1, 19.0 .. 65.7); first row at 2.8; zero tests 69.5; per event, records included, 35.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.56 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 386 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 142 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 141 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.04 / 14.0 | 1170 / 0 / 0 | 1108 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 142 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.1 | 90 / 0 / 0 | 190 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.07 / 10.5 | 765 / 0 / 0 | 509 | 9 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 1.4 | 225 / 0 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.10 / 0.9 | 900 / 0 / 0 | 142 | 1 | 0 |

**OK**
