# 20261228-143006-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **58.5 ms** (sd 7.5, 43.6 .. 91.0); first row at 6.9; zero tests 52.1; per event, records included, 268.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.60 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8027 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.29 / 0.5 | 6 / 2997 / 0 | 3006 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.36 / 0.7 | 6 / 2997 / 0 | 3009 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 8.62 / 18.8 | 152 / 75924 / 0 | 24026 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.64 / 1.4 | 8 / 3996 / 0 | 3005 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.37 / 3.7 | 10 / 4995 / 0 | 4008 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 31.29 / 18.8 | 398 / 198801 / 0 | 11014 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 24.31 / 5.8 | 252 / 125874 / 0 | 4006 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 28.62 / 3.5 | 322 / 160839 / 0 | 3007 | 0 | 0 |

**OK**
