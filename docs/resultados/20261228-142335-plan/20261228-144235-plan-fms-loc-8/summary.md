# 20261228-144235-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **57.9 ms** (sd 6.8, 41.7 .. 87.9); first row at 7.0; zero tests 51.2; per event, records included, 265.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.60 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8027 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.30 / 0.6 | 6 / 2997 / 0 | 3005 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.34 / 0.8 | 6 / 2997 / 0 | 3007 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 8.55 / 19.0 | 152 / 75924 / 0 | 24028 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.65 / 1.4 | 8 / 3996 / 0 | 3005 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.18 / 3.6 | 10 / 4995 / 0 | 4007 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 30.98 / 19.0 | 398 / 198801 / 0 | 11013 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 23.84 / 5.7 | 252 / 125874 / 0 | 4007 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 28.38 / 3.4 | 322 / 160839 / 0 | 3006 | 0 | 0 |

**OK**
