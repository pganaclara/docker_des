# 20261216-151311-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **38.4 ms** (sd 10.4, 26.4 .. 58.0); first row at 3.6; zero tests 71.7; per event, records included, 39.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.47 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 137 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 136 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 21.5 | 990 / 0 / 0 | 1084 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 138 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.6 | 90 / 0 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 24.1 | 405 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 7.9 | 90 / 0 / 0 | 184 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 5.6 | 45 / 0 / 0 | 141 | 0 | 0 |

**OK**
