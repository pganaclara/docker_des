# 20261216-105359-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **53.9 ms** (sd 11.3, 26.8 .. 95.2); first row at 6.7; zero tests 76.9; per event, records included, 93.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.45 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 8029 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.47 / 1.2 | 63 / 2940 / 0 | 3012 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.41 / 1.4 | 63 / 2940 / 0 | 3009 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 5.77 / 16.7 | 1029 / 48020 / 0 | 24027 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.75 / 2.0 | 84 / 3920 / 0 | 3008 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.90 / 4.0 | 105 / 4900 / 0 | 4009 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 8.61 / 12.1 | 924 / 43120 / 0 | 11014 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 3.15 / 5.2 | 357 / 16660 / 0 | 4009 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 11.07 / 0.9 | 1134 / 52920 / 0 | 3008 | 0 | 0 |

**OK**
