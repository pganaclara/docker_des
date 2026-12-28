# 20261228-145456-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **57.5 ms** (sd 6.9, 40.0 .. 94.7); first row at 7.0; zero tests 50.9; per event, records included, 267.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.61 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8034 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.30 / 0.5 | 6 / 2997 / 0 | 3008 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.34 / 0.7 | 6 / 2997 / 0 | 3009 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 8.49 / 19.1 | 152 / 75924 / 0 | 24051 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.55 / 1.5 | 8 / 3996 / 0 | 3008 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.24 / 3.6 | 10 / 4995 / 0 | 4010 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 30.70 / 18.9 | 398 / 198801 / 0 | 11013 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 24.08 / 5.7 | 252 / 125874 / 0 | 4007 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 28.67 / 3.5 | 322 / 160839 / 0 | 3010 | 1 | 0 |

**OK**
