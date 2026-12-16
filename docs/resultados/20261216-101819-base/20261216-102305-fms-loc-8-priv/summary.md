# 20261216-102305-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **48.2 ms** (sd 9.8, 32.6 .. 70.0); first row at 5.7; zero tests 83.5; per event, records included, 49.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 4.45 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 383 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.55 / 0.8 | 135 / 0 / 0 | 143 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.91 / 1.3 | 135 / 0 / 0 | 147 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 6.36 / 17.4 | 2205 / 0 / 0 | 1084 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.93 / 1.5 | 180 / 0 / 0 | 144 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.13 / 3.0 | 225 / 0 / 0 | 189 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 9.98 / 13.6 | 1980 / 0 / 0 | 496 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 3.84 / 2.2 | 765 / 0 / 0 | 186 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 15.15 / 0.9 | 2430 / 0 / 0 | 140 | 0 | 0 |

**OK**
