# 20261216-151649-fms-loc-1

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 45 signed records checked
- step: **55.3 ms** (sd 5.3, 38.9 .. 68.9); first row at 0.6; zero tests 36.0; per event, records included, 55.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.03 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | LC10 LRobot1 LC22 LRobot3 LMill4 LRobot5 LLathe6 LRobot7 LRobot8 LAM9 LRobot10 LAM11 LRobot12 LAM13 LC314 LPD15 | 538 | 39 | 0 | 39 | 0.03 / 53.9 | 1755 / 0 / 0 | 1847 | 0 | 0 |

**OK**
