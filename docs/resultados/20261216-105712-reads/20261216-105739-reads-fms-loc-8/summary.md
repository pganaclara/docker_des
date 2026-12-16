# 20261216-105739-reads-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **39.6 ms** (sd 16.6, 20.5 .. 72.7); first row at 3.1; zero tests 90.2; per event, records included, 40.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.82 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 140 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 140 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.04 / 15.8 | 1170 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 139 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.4 | 90 / 0 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.09 / 12.4 | 765 / 0 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.02 / 1.4 | 225 / 0 / 0 | 182 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.12 / 1.0 | 900 / 0 / 0 | 139 | 0 | 0 |

**OK**
