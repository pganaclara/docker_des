# 20261216-161426-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **86.9 ms** (sd 18.5, 49.2 .. 164.8); first row at 8.8; zero tests 90.9; per event, records included, 363.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 7.86 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8030 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.52 / 1.4 | 63 / 2940 / 0 | 3021 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.82 / 1.6 | 63 / 2940 / 0 | 3021 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 19.75 / 26.9 | 1596 / 74480 / 0 | 24039 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 1.11 / 2.3 | 84 / 3920 / 0 | 3019 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.18 / 5.3 | 105 / 4900 / 0 | 4019 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 37.06 / 27.2 | 4179 / 195020 / 0 | 11013 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 37.07 / 8.6 | 2646 / 123480 / 0 | 4009 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 41.94 / 5.3 | 3381 / 157780 / 0 | 3008 | 0 | 0 |

**OK**
