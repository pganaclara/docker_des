# 20261216-153141-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1695.2 ms** (sd 1191.3, 307.3 .. 4509.9); first row at 4.4; zero tests 40.3; per event, records included, 1962.9 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 11.52 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 554 | 60 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.35 / 0.5 | 135 / 0 / 0 | 322 | 7 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.48 / 0.6 | 135 / 0 / 0 | 323 | 8 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 9.15 / 19.7 | 3420 / 0 / 0 | 1338 | 100 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.50 / 0.7 | 180 / 0 / 0 | 319 | 6 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.50 / 1.5 | 225 / 0 / 0 | 361 | 9 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 31.61 / 19.9 | 8955 / 0 / 0 | 672 | 47 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 22.52 / 5.9 | 5670 / 0 / 0 | 358 | 19 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 30.20 / 3.4 | 7245 / 0 / 0 | 287 | 6 | 0 |

**OK**
