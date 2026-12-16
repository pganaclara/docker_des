# 20261216-110431-fms-loc-2

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 90 signed records checked
- step: **42.2 ms** (sd 19.8, 21.1 .. 74.3); first row at 0.7; zero tests 62.0; per event, records included, 42.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.00 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 97 | 0 | 0 |
| 1 | LC10 LRobot1 LC22 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 30 | 25 | 4 | 29 | 0.07 / 15.6 | 1305 / 0 / 0 | 1217 | 0 | 0 |
| 2 | LLathe6 LAM9 LAM11 LAM13 LC314 LPD15 | 76 | 14 | 19 | 33 | 0.16 / 12.6 | 1485 / 0 / 0 | 722 | 0 | 0 |

**OK**
