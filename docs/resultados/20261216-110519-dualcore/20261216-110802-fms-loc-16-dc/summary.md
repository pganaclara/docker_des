# 20261216-110802-fms-loc-16-dc

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **31.0 ms** (sd 4.5, 23.2 .. 41.7); first row at 8.0; zero tests 315.7; per event, records included, 32.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.05 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 762 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 143 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.9 | 45 / 0 / 0 | 141 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 141 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 1.1 | 45 / 0 / 0 | 140 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 143 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 183 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 184 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 2.8 | 135 / 0 / 0 | 229 | 0 | 0 |
| 9 | LRobot8 | 6 | 5 | 4 | 9 | 0.05 / 6.3 | 405 / 0 / 0 | 321 | 0 | 0 |
| 10 | LAM9 | 7 | 3 | 4 | 7 | 0.04 / 6.0 | 315 / 0 / 0 | 231 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.01 / 6.7 | 225 / 0 / 0 | 325 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.01 / 4.1 | 135 / 0 / 0 | 232 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 6.3 | 225 / 0 / 0 | 324 | 0 | 0 |
| 14 | LAM13 | 17 | 3 | 8 | 11 | 0.04 / 6.6 | 495 / 0 / 0 | 232 | 0 | 0 |
| 15 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 1.9 | 225 / 0 / 0 | 187 | 0 | 0 |
| 16 | LPD15 | 34 | 1 | 19 | 20 | 0.24 / 0.9 | 900 / 0 / 0 | 139 | 0 | 0 |

**OK**
