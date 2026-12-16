# 20261216-151440-fms-loc-1

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 45 signed records checked
- step: **53.1 ms** (sd 6.0, 43.2 .. 77.4); first row at 1.1; zero tests 35.8; per event, records included, 53.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.95 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | LC10 LRobot1 LC22 LRobot3 LMill4 LRobot5 LLathe6 LRobot7 LRobot8 LAM9 LRobot10 LAM11 LRobot12 LAM13 LC314 LPD15 | 538 | 39 | 0 | 39 | 0.03 / 51.4 | 1755 / 0 / 0 | 1847 | 0 | 0 |

**OK**
