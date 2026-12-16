# 20261216-155701-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **78.0 ms** (sd 14.8, 47.8 .. 143.7); first row at 8.2; zero tests 79.8; per event, records included, 337.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 5.92 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8031 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.50 / 1.2 | 63 / 2940 / 0 | 3020 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.71 / 1.6 | 63 / 2940 / 0 | 3018 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 17.47 / 24.7 | 1596 / 74480 / 0 | 24037 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 1.03 / 2.1 | 84 / 3920 / 0 | 3016 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.14 / 4.7 | 105 / 4900 / 0 | 4019 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 34.75 / 25.0 | 4179 / 195020 / 0 | 11015 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 34.34 / 8.0 | 2646 / 123480 / 0 | 4010 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 38.80 / 4.9 | 3381 / 157780 / 0 | 3010 | 0 | 0 |

**OK**
