# 20261228-135257-fms-loc-8-dc

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **22.2 ms** (sd 1.7, 19.4 .. 25.5); first row at 3.1; zero tests 60.6; per event, records included, 22.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.26 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 380 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 137 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 138 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 17.6 | 990 / 0 / 0 | 1082 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 136 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 181 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 19.0 | 405 / 0 / 0 | 499 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 7.1 | 90 / 0 / 0 | 186 | 2 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 4.5 | 45 / 0 / 0 | 139 | 0 | 0 |

**OK**
