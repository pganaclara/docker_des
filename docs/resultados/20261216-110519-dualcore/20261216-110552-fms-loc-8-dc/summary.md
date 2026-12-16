# 20261216-110552-fms-loc-8-dc

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **27.7 ms** (sd 3.2, 22.1 .. 39.5); first row at 3.1; zero tests 103.3; per event, records included, 28.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.79 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 143 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 141 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.06 / 17.7 | 1170 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 142 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 186 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.08 / 13.4 | 765 / 0 / 0 | 499 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 1.6 | 225 / 0 / 0 | 184 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.10 / 1.1 | 900 / 0 / 0 | 141 | 0 | 0 |

**OK**
