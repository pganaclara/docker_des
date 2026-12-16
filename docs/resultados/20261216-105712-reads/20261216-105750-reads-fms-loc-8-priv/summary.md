# 20261216-105750-reads-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **35.5 ms** (sd 9.8, 24.3 .. 59.5); first row at 5.2; zero tests 61.0; per event, records included, 36.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.49 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.39 / 0.7 | 135 / 0 / 0 | 143 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.38 / 0.9 | 135 / 0 / 0 | 141 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 5.05 / 15.1 | 2205 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.66 / 1.0 | 180 / 0 / 0 | 142 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.63 / 2.3 | 225 / 0 / 0 | 190 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 6.93 / 10.6 | 1980 / 0 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 2.43 / 1.9 | 765 / 0 / 0 | 184 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 10.23 / 1.1 | 2430 / 0 / 0 | 139 | 0 | 0 |

**OK**
