# 20261228-134346-fms-loc-8-all

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **28.6 ms** (sd 10.9, 20.4 .. 52.3); first row at 2.9; zero tests 50.6; per event, records included, 29.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.20 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 387 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 139 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.00 / 0.4 | 45 / 0 / 0 | 142 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 16.7 | 990 / 0 / 0 | 1107 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.00 / 0.5 | 45 / 0 / 0 | 140 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.5 | 90 / 0 / 0 | 187 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 18.6 | 405 / 0 / 0 | 508 | 9 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 5.9 | 90 / 0 / 0 | 186 | 2 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 3.9 | 45 / 0 / 0 | 142 | 1 | 0 |

**OK**
