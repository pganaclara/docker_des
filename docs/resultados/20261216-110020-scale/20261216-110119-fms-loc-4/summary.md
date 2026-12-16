# 20261216-110119-fms-loc-4

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 4 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 180 signed records checked
- step: **43.4 ms** (sd 19.7, 21.5 .. 79.3); first row at 2.2; zero tests 66.5; per event, records included, 43.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.83 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 192 | 0 | 0 |
| 1 | LC10 LC22 | 4 | 2 | 0 | 2 | 0.01 / 1.1 | 90 / 0 / 0 | 187 | 0 | 0 |
| 2 | LRobot1 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 26 | 23 | 4 | 27 | 0.04 / 15.6 | 1215 / 0 / 0 | 1152 | 23 | 0 |
| 3 | LLathe6 LAM9 LAM11 LAM13 | 30 | 11 | 8 | 19 | 0.07 / 12.1 | 855 / 0 / 0 | 589 | 0 | 0 |
| 4 | LC314 LPD15 | 46 | 3 | 19 | 22 | 0.12 / 2.5 | 990 / 0 / 0 | 232 | 3 | 0 |

**OK**
