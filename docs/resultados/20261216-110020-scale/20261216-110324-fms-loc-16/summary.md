# 20261216-110324-fms-loc-16

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **42.6 ms** (sd 18.6, 23.2 .. 72.6); first row at 8.2; zero tests 263.6; per event, records included, 46.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.99 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 760 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 143 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 140 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 138 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 142 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 141 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.5 | 90 / 0 / 0 | 186 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.5 | 90 / 0 / 0 | 184 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 2.5 | 135 / 0 / 0 | 229 | 0 | 0 |
| 9 | LRobot8 | 6 | 5 | 4 | 9 | 0.05 / 5.0 | 405 / 0 / 0 | 323 | 0 | 0 |
| 10 | LAM9 | 7 | 3 | 4 | 7 | 0.03 / 5.4 | 315 / 0 / 0 | 235 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.01 / 5.4 | 225 / 0 / 0 | 320 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.01 / 3.4 | 135 / 0 / 0 | 232 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 5.2 | 225 / 0 / 0 | 320 | 0 | 0 |
| 14 | LAM13 | 17 | 3 | 8 | 11 | 0.12 / 7.0 | 495 / 0 / 0 | 230 | 0 | 0 |
| 15 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 1.8 | 225 / 0 / 0 | 183 | 0 | 0 |
| 16 | LPD15 | 34 | 1 | 19 | 20 | 0.09 / 0.8 | 900 / 0 / 0 | 139 | 0 | 0 |

**OK**
