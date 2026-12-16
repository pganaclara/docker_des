# 20261216-151955-fms-loc-8-dc

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **34.1 ms** (sd 3.2, 29.4 .. 42.8); first row at 4.3; zero tests 100.4; per event, records included, 35.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.74 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 144 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 144 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 24.5 | 990 / 0 / 0 | 1107 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 1.1 | 45 / 0 / 0 | 142 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 185 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.02 / 27.7 | 405 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 10.2 | 90 / 0 / 0 | 186 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.07 / 6.4 | 45 / 0 / 0 | 143 | 0 | 0 |

**OK**
