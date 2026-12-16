# 20261216-151714-fms-loc-4

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 4 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 180 signed records checked
- step: **49.8 ms** (sd 17.1, 29.0 .. 82.7); first row at 2.1; zero tests 80.7; per event, records included, 50.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.47 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 191 | 0 | 0 |
| 1 | LC10 LC22 | 4 | 2 | 0 | 2 | 0.01 / 1.3 | 90 / 0 / 0 | 184 | 0 | 0 |
| 2 | LRobot1 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 57 | 23 | 0 | 23 | 0.01 / 23.2 | 1035 / 0 / 0 | 1152 | 23 | 0 |
| 3 | LLathe6 LAM9 LAM11 LAM13 | 193 | 11 | 0 | 11 | 0.01 / 27.8 | 495 / 0 / 0 | 590 | 0 | 0 |
| 4 | LC314 LPD15 | 284 | 3 | 0 | 3 | 0.02 / 12.7 | 135 / 0 / 0 | 229 | 0 | 0 |

**OK**
