# 20261216-110010-fms-loc-8-all

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **37.0 ms** (sd 14.7, 21.3 .. 68.3); first row at 3.5; zero tests 73.8; per event, records included, 39.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.66 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 141 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 141 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.04 / 14.9 | 1170 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 140 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.2 | 90 / 0 / 0 | 186 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.08 / 10.7 | 765 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 1.4 | 225 / 0 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.12 / 0.7 | 900 / 0 / 0 | 140 | 0 | 0 |

**OK**
