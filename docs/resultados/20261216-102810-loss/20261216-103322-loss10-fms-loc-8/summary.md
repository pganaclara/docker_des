# 20261216-103322-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **2200.4 ms** (sd 2316.7, 326.5 .. 11757.6); first row at 4.5; zero tests 43.1; per event, records included, 2314.9 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 3.78 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 543 | 54 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.41 / 0.7 | 135 / 0 / 0 | 313 | 4 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.38 / 0.7 | 135 / 0 / 0 | 323 | 12 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 5.87 / 17.0 | 2205 / 0 / 0 | 1360 | 125 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.58 / 0.8 | 180 / 0 / 0 | 316 | 2 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.57 / 1.9 | 225 / 0 / 0 | 367 | 9 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 8.76 / 11.6 | 1980 / 0 / 0 | 688 | 38 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 3.62 / 1.6 | 765 / 0 / 0 | 353 | 7 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 11.28 / 0.7 | 2430 / 0 / 0 | 308 | 8 | 0 |

**OK**
