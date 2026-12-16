# 20261216-150746-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **68.3 ms** (sd 6.6, 55.2 .. 89.8); first row at 4.9; zero tests 75.1; per event, records included, 69.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 15.69 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 383 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.59 / 0.8 | 135 / 0 / 0 | 170 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.97 / 1.1 | 135 / 0 / 0 | 166 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 12.74 / 24.7 | 3420 / 0 / 0 | 1100 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.69 / 1.8 | 180 / 0 / 0 | 170 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.90 / 3.0 | 225 / 0 / 0 | 213 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 36.70 / 24.3 | 8955 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 32.49 / 8.6 | 5670 / 0 / 0 | 192 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 41.47 / 5.4 | 7245 / 0 / 0 | 146 | 0 | 0 |

**OK**
