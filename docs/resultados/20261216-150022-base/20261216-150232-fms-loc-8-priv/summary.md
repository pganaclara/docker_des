# 20261216-150232-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **68.5 ms** (sd 10.4, 49.6 .. 94.4); first row at 4.5; zero tests 60.3; per event, records included, 69.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 15.04 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 387 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.45 / 0.8 | 135 / 0 / 0 | 172 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.55 / 1.1 | 135 / 0 / 0 | 173 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 11.98 / 22.7 | 3420 / 0 / 0 | 1123 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.81 / 2.0 | 180 / 0 / 0 | 170 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.93 / 2.1 | 225 / 0 / 0 | 218 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 39.92 / 23.3 | 8955 / 0 / 0 | 509 | 9 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 29.87 / 7.1 | 5670 / 0 / 0 | 194 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 37.43 / 4.5 | 7245 / 0 / 0 | 147 | 0 | 0 |

**OK**
