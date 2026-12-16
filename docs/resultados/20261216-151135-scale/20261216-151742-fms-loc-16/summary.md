# 20261216-151742-fms-loc-16

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **48.6 ms** (sd 13.2, 31.3 .. 82.1); first row at 10.8; zero tests 232.8; per event, records included, 52.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.99 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 761 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 1.0 | 45 / 0 / 0 | 141 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 144 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 141 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 143 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 141 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 185 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.7 | 90 / 0 / 0 | 185 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 2.7 | 135 / 0 / 0 | 228 | 0 | 0 |
| 9 | LRobot8 | 37 | 5 | 0 | 5 | 0.02 / 13.4 | 225 / 0 / 0 | 326 | 0 | 0 |
| 10 | LAM9 | 37 | 3 | 0 | 3 | 0.01 / 9.7 | 135 / 0 / 0 | 232 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.01 / 7.6 | 225 / 0 / 0 | 320 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.01 / 4.9 | 135 / 0 / 0 | 229 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 6.9 | 225 / 0 / 0 | 319 | 0 | 0 |
| 14 | LAM13 | 150 | 3 | 0 | 3 | 0.01 / 22.5 | 135 / 0 / 0 | 229 | 0 | 0 |
| 15 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 10.5 | 90 / 0 / 0 | 182 | 0 | 0 |
| 16 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 6.7 | 45 / 0 / 0 | 142 | 0 | 0 |

**OK**
