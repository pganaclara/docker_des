# 20261228-134606-fms-loc-4

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 4 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 180 signed records checked
- step: **27.6 ms** (sd 11.3, 18.7 .. 50.4); first row at 1.3; zero tests 41.0; per event, records included, 27.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.14 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 194 | 0 | 0 |
| 1 | LC10 LC22 | 4 | 2 | 0 | 2 | 0.01 / 1.0 | 90 / 0 / 0 | 186 | 2 | 0 |
| 2 | LRobot1 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 57 | 23 | 0 | 23 | 0.01 / 16.6 | 1035 / 0 / 0 | 1126 | 0 | 0 |
| 3 | LLathe6 LAM9 LAM11 LAM13 | 193 | 11 | 0 | 11 | 0.01 / 18.6 | 495 / 0 / 0 | 587 | 0 | 0 |
| 4 | LC314 LPD15 | 284 | 3 | 0 | 3 | 0.01 / 8.5 | 135 / 0 / 0 | 232 | 3 | 0 |

**OK**
