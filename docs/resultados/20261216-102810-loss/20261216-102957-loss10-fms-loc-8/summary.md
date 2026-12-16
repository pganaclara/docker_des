# 20261216-102957-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1380.0 ms** (sd 1132.7, 306.8 .. 5638.3); first row at 4.3; zero tests 43.2; per event, records included, 1711.3 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 4.09 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 535 | 43 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.41 / 0.6 | 135 / 0 / 0 | 275 | 3 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.44 / 0.6 | 135 / 0 / 0 | 268 | 2 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 5.13 / 15.5 | 2205 / 0 / 0 | 1299 | 111 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.54 / 0.7 | 180 / 0 / 0 | 273 | 3 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.86 / 1.7 | 225 / 0 / 0 | 322 | 8 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 7.45 / 11.2 | 1980 / 0 / 0 | 641 | 39 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 2.86 / 1.9 | 765 / 0 / 0 | 310 | 10 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 11.17 / 0.7 | 2430 / 0 / 0 | 250 | 1 | 0 |

**OK**
