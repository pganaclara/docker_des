# 20261228-141413-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1643.9 ms** (sd 1106.0, 59.3 .. 4557.7); first row at 6.7; zero tests 43.8; per event, records included, 2148.3 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.72 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 548 | 67 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.31 / 0.6 | 6 / 129 / 0 | 294 | 5 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.30 / 0.6 | 6 / 129 / 0 | 294 | 4 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 8.04 / 19.4 | 152 / 3268 / 0 | 1328 | 107 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.45 / 1.1 | 8 / 172 / 0 | 297 | 9 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.78 / 2.6 | 10 / 215 / 0 | 340 | 8 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 30.83 / 20.8 | 398 / 8557 / 0 | 667 | 48 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 21.53 / 5.1 | 252 / 5418 / 0 | 321 | 8 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 27.85 / 3.1 | 322 / 6923 / 0 | 266 | 5 | 0 |

**OK**
