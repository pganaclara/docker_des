# 20261216-110301-fms-loc-4

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 4 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 180 signed records checked
- step: **47.3 ms** (sd 21.0, 21.4 .. 79.2); first row at 3.3; zero tests 78.9; per event, records included, 47.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.98 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 194 | 0 | 0 |
| 1 | LC10 LC22 | 4 | 2 | 0 | 2 | 0.01 / 1.2 | 90 / 0 / 0 | 188 | 2 | 0 |
| 2 | LRobot1 LRobot3 LMill4 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 26 | 23 | 4 | 27 | 0.05 / 16.5 | 1215 / 0 / 0 | 1127 | 0 | 0 |
| 3 | LLathe6 LAM9 LAM11 LAM13 | 30 | 11 | 8 | 19 | 0.07 / 13.0 | 855 / 0 / 0 | 586 | 0 | 0 |
| 4 | LC314 LPD15 | 46 | 3 | 19 | 22 | 0.10 / 2.6 | 990 / 0 / 0 | 232 | 3 | 0 |

**OK**
