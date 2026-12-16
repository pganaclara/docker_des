# 20261216-152346-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1922.1 ms** (sd 1758.2, 359.9 .. 8797.4); first row at 4.0; zero tests 41.2; per event, records included, 2288.8 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 11.00 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 564 | 70 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.46 / 0.6 | 135 / 0 / 0 | 352 | 8 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.34 / 0.5 | 135 / 0 / 0 | 346 | 3 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 9.03 / 19.3 | 3420 / 0 / 0 | 1375 | 106 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.50 / 0.9 | 180 / 0 / 0 | 347 | 4 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.73 / 1.8 | 225 / 0 / 0 | 392 | 6 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 32.75 / 20.3 | 8955 / 0 / 0 | 696 | 46 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 22.93 / 5.7 | 5670 / 0 / 0 | 361 | 8 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 28.12 / 3.5 | 7245 / 0 / 0 | 308 | 2 | 0 |

**OK**
