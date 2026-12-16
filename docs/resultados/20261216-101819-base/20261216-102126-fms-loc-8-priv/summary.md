# 20261216-102126-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **44.4 ms** (sd 10.7, 31.4 .. 72.5); first row at 5.8; zero tests 71.2; per event, records included, 45.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 4.50 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.58 / 1.6 | 135 / 0 / 0 | 143 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.50 / 0.9 | 135 / 0 / 0 | 144 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 6.07 / 16.1 | 2205 / 0 / 0 | 1081 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.75 / 1.3 | 180 / 0 / 0 | 143 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.22 / 2.7 | 225 / 0 / 0 | 190 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 8.39 / 11.9 | 1980 / 0 / 0 | 502 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 3.57 / 2.5 | 765 / 0 / 0 | 188 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 13.52 / 0.8 | 2430 / 0 / 0 | 141 | 0 | 0 |

**OK**
