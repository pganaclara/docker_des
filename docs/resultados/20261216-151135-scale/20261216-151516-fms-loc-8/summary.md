# 20261216-151516-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **40.3 ms** (sd 11.2, 27.0 .. 63.1); first row at 3.8; zero tests 78.6; per event, records included, 42.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.46 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 384 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 144 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 142 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 21.7 | 990 / 0 / 0 | 1107 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 142 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.7 | 90 / 0 / 0 | 190 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 25.5 | 405 / 0 / 0 | 500 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 9.5 | 90 / 0 / 0 | 184 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 6.2 | 45 / 0 / 0 | 144 | 1 | 0 |

**OK**
