# 20261228-150313-reads-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **28.7 ms** (sd 10.1, 20.8 .. 49.0); first row at 2.9; zero tests 56.1; per event, records included, 29.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.18 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 384 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.02 / 0.5 | 45 / 0 / 0 | 142 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.02 / 0.5 | 45 / 0 / 0 | 142 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.02 / 17.2 | 990 / 0 / 0 | 1108 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.02 / 0.5 | 45 / 0 / 0 | 139 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.02 / 1.5 | 90 / 0 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.04 / 19.0 | 405 / 0 / 0 | 499 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.03 / 6.4 | 90 / 0 / 0 | 185 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.03 / 4.5 | 45 / 0 / 0 | 142 | 1 | 0 |

**OK**
