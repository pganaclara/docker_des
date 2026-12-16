# 20261216-151106-fms-loc-8-chg

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **17.4 ms** (sd 11.2, 3.1 .. 38.3); first row at 3.1; zero tests 18.6; per event, records included, 18.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.55 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 385 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 104 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 102 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 9.4 | 990 / 0 / 0 | 545 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.1 | 45 / 0 / 0 | 108 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 0.2 | 90 / 0 / 0 | 118 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 13.2 | 405 / 0 / 0 | 274 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 4.1 | 90 / 0 / 0 | 153 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 2.8 | 45 / 0 / 0 | 126 | 1 | 0 |

**OK**
