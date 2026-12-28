# 20261228-141803-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1643.0 ms** (sd 1198.9, 82.8 .. 6207.6); first row at 7.2; zero tests 50.6; per event, records included, 2014.3 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.70 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 544 | 65 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.33 / 0.6 | 6 / 129 / 0 | 308 | 7 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.33 / 0.6 | 6 / 129 / 0 | 307 | 3 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 9.09 / 19.8 | 152 / 3268 / 0 | 1334 | 124 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.50 / 1.7 | 8 / 172 / 0 | 304 | 6 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.25 / 2.9 | 10 / 215 / 0 | 355 | 10 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 34.32 / 23.0 | 398 / 8557 / 0 | 644 | 42 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 27.51 / 7.0 | 252 / 5418 / 0 | 308 | 5 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 31.33 / 3.7 | 322 / 6923 / 0 | 259 | 5 | 0 |

**OK**
