# 20261216-152803-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1361.5 ms** (sd 647.0, 366.8 .. 2964.0); first row at 4.1; zero tests 42.5; per event, records included, 1512.3 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 11.71 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 571 | 63 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.36 / 0.7 | 135 / 0 / 0 | 289 | 3 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.33 / 0.5 | 135 / 0 / 0 | 291 | 7 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 9.40 / 20.7 | 3420 / 0 / 0 | 1298 | 109 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.51 / 0.7 | 180 / 0 / 0 | 287 | 7 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.61 / 1.9 | 225 / 0 / 0 | 341 | 16 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 30.34 / 19.5 | 8955 / 0 / 0 | 610 | 44 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 21.85 / 5.9 | 5670 / 0 / 0 | 302 | 13 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 27.13 / 3.4 | 7245 / 0 / 0 | 234 | 3 | 0 |

**OK**
