# 20261216-151247-fms-loc-2

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 90 signed records checked
- step: **45.8 ms** (sd 12.7, 29.7 .. 74.2); first row at 0.7; zero tests 60.6; per event, records included, 46.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.69 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 97 | 0 | 0 |
| 1 | LC10 LRobot1 LC22 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 61 | 25 | 0 | 25 | 0.02 / 21.0 | 1125 / 0 / 0 | 1217 | 0 | 0 |
| 2 | LLathe6 LAM9 LAM11 LAM13 LC314 LPD15 | 477 | 14 | 0 | 14 | 0.02 / 33.7 | 630 / 0 / 0 | 722 | 0 | 0 |

**OK**
