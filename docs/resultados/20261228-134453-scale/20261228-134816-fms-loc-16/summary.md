# 20261228-134816-fms-loc-16

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **32.6 ms** (sd 13.6, 21.8 .. 65.9); first row at 7.3; zero tests 164.2; per event, records included, 34.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.90 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 767 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 144 | 1 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 142 | 1 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 141 | 1 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 140 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.00 / 0.5 | 45 / 0 / 0 | 141 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.3 | 90 / 0 / 0 | 188 | 2 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.3 | 90 / 0 / 0 | 188 | 2 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.00 / 1.8 | 135 / 0 / 0 | 233 | 3 | 0 |
| 9 | LRobot8 | 37 | 5 | 0 | 5 | 0.01 / 9.3 | 225 / 0 / 0 | 327 | 5 | 0 |
| 10 | LAM9 | 37 | 3 | 0 | 3 | 0.01 / 6.7 | 135 / 0 / 0 | 236 | 3 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.01 / 4.9 | 225 / 0 / 0 | 329 | 5 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.01 / 2.9 | 135 / 0 / 0 | 236 | 3 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 5.3 | 225 / 0 / 0 | 327 | 5 | 0 |
| 14 | LAM13 | 150 | 3 | 0 | 3 | 0.01 / 15.6 | 135 / 0 / 0 | 230 | 0 | 0 |
| 15 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 7.1 | 90 / 0 / 0 | 184 | 0 | 0 |
| 16 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 4.6 | 45 / 0 / 0 | 143 | 1 | 0 |

**OK**
