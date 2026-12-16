# 20261216-103659-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1795.6 ms** (sd 1093.7, 326.4 .. 4187.1); first row at 4.2; zero tests 43.8; per event, records included, 2020.0 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 3.51 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 563 | 62 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.39 / 0.6 | 135 / 0 / 0 | 302 | 7 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.40 / 0.7 | 135 / 0 / 0 | 300 | 3 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 5.55 / 15.5 | 2205 / 0 / 0 | 1335 | 110 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.61 / 1.0 | 180 / 0 / 0 | 300 | 6 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.66 / 1.6 | 225 / 0 / 0 | 352 | 14 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 7.98 / 11.2 | 1980 / 0 / 0 | 690 | 48 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 3.02 / 1.8 | 765 / 0 / 0 | 338 | 8 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 10.87 / 0.7 | 2430 / 0 / 0 | 287 | 4 | 0 |

**OK**
