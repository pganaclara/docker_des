# 20261216-110243-fms-loc-1

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 45 signed records checked
- step: **39.1 ms** (sd 6.3, 29.4 .. 53.9); first row at 0.7; zero tests 37.7; per event, records included, 39.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.43 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | LC10 LRobot1 LC22 LRobot3 LMill4 LRobot5 LLathe6 LRobot7 LRobot8 LAM9 LRobot10 LAM11 LRobot12 LAM13 LC314 LPD15 | 106 | 39 | 19 | 58 | 0.21 / 27.5 | 2610 / 0 / 0 | 1846 | 0 | 0 |

**OK**
