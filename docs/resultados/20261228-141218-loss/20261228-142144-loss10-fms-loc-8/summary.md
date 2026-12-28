# 20261228-142144-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1902.2 ms** (sd 1505.6, 56.7 .. 7558.2); first row at 6.1; zero tests 38.4; per event, records included, 2292.2 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.61 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 555 | 62 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.28 / 0.7 | 6 / 129 / 0 | 313 | 3 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.29 / 0.6 | 6 / 129 / 0 | 309 | 3 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 7.52 / 17.6 | 152 / 3268 / 0 | 1354 | 116 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.43 / 0.7 | 8 / 172 / 0 | 311 | 2 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.92 / 3.0 | 10 / 215 / 0 | 369 | 18 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 29.23 / 18.8 | 398 / 8557 / 0 | 670 | 38 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 19.52 / 4.8 | 252 / 5418 / 0 | 337 | 7 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 23.63 / 3.0 | 322 / 6923 / 0 | 290 | 5 | 0 |

**OK**
