# 20261216-110440-fms-loc-4

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 4 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 180 signed records checked
- step: **44.7 ms** (sd 21.2, 18.7 .. 79.9); first row at 2.4; zero tests 75.9; per event, records included, 45.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.86 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 192 | 0 | 0 |
| 1 | LC10 LC22 | 4 | 2 | 0 | 2 | 0.01 / 1.2 | 90 / 0 / 0 | 188 | 2 | 0 |
| 2 | LRobot1 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 26 | 23 | 4 | 27 | 0.04 / 15.7 | 1215 / 0 / 0 | 1128 | 0 | 0 |
| 3 | LLathe6 LAM9 LAM11 LAM13 | 30 | 11 | 8 | 19 | 0.07 / 12.5 | 855 / 0 / 0 | 587 | 0 | 0 |
| 4 | LC314 LPD15 | 46 | 3 | 19 | 22 | 0.10 / 2.3 | 990 / 0 / 0 | 232 | 3 | 0 |

**OK**
