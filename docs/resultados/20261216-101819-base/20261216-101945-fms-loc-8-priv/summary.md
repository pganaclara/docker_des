# 20261216-101945-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **49.5 ms** (sd 9.7, 35.1 .. 70.0); first row at 5.7; zero tests 77.2; per event, records included, 50.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 4.67 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.55 / 1.2 | 135 / 0 / 0 | 147 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.70 / 1.0 | 135 / 0 / 0 | 147 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 7.50 / 17.6 | 2205 / 0 / 0 | 1084 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.85 / 1.1 | 180 / 0 / 0 | 142 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.05 / 2.4 | 225 / 0 / 0 | 188 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 10.74 / 13.4 | 1980 / 0 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 4.31 / 2.4 | 765 / 0 / 0 | 187 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 15.76 / 0.9 | 2430 / 0 / 0 | 141 | 0 | 0 |

**OK**
