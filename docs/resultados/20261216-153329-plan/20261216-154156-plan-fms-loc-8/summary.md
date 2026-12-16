# 20261216-154156-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **75.1 ms** (sd 14.8, 47.2 .. 147.1); first row at 8.2; zero tests 78.1; per event, records included, 320.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 6.21 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8030 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.45 / 1.3 | 63 / 2940 / 0 | 3020 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.71 / 1.5 | 63 / 2940 / 0 | 3018 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 16.65 / 24.2 | 1596 / 74480 / 0 | 24032 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 1.06 / 2.1 | 84 / 3920 / 0 | 3019 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.07 / 4.9 | 105 / 4900 / 0 | 4019 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 32.66 / 24.2 | 4179 / 195020 / 0 | 11015 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 33.18 / 7.9 | 2646 / 123480 / 0 | 4011 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 36.26 / 4.8 | 3381 / 157780 / 0 | 3009 | 0 | 0 |

**OK**
