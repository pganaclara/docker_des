# 20261216-151324-fms-loc-16

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **43.1 ms** (sd 12.6, 27.8 .. 70.9); first row at 8.6; zero tests 229.3; per event, records included, 44.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.96 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 759 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 143 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.9 | 45 / 0 / 0 | 138 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 1.0 | 45 / 0 / 0 | 138 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 139 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 137 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.5 | 90 / 0 / 0 | 182 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.3 | 90 / 0 / 0 | 183 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 2.2 | 135 / 0 / 0 | 232 | 0 | 0 |
| 9 | LRobot8 | 37 | 5 | 0 | 5 | 0.01 / 12.2 | 225 / 0 / 0 | 322 | 0 | 0 |
| 10 | LAM9 | 37 | 3 | 0 | 3 | 0.01 / 9.5 | 135 / 0 / 0 | 231 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.01 / 7.1 | 225 / 0 / 0 | 321 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.01 / 5.2 | 135 / 0 / 0 | 234 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 6.2 | 225 / 0 / 0 | 322 | 0 | 0 |
| 14 | LAM13 | 150 | 3 | 0 | 3 | 0.01 / 20.6 | 135 / 0 / 0 | 229 | 0 | 0 |
| 15 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 9.6 | 90 / 0 / 0 | 183 | 0 | 0 |
| 16 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 6.2 | 45 / 0 / 0 | 140 | 0 | 0 |

**OK**
