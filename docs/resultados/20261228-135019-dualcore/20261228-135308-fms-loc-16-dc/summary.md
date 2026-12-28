# 20261228-135308-fms-loc-16-dc

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **23.2 ms** (sd 1.3, 20.9 .. 28.5); first row at 6.9; zero tests 177.3; per event, records included, 24.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.84 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 758 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 141 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 136 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 138 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 138 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.00 / 0.5 | 45 / 0 / 0 | 138 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.1 | 90 / 0 / 0 | 184 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.00 / 1.2 | 90 / 0 / 0 | 183 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 2.1 | 135 / 0 / 0 | 228 | 0 | 0 |
| 9 | LRobot8 | 37 | 5 | 0 | 5 | 0.01 / 9.4 | 225 / 0 / 0 | 321 | 0 | 0 |
| 10 | LAM9 | 37 | 3 | 0 | 3 | 0.01 / 6.2 | 135 / 0 / 0 | 231 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.00 / 4.9 | 225 / 0 / 0 | 319 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.00 / 3.7 | 135 / 0 / 0 | 227 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 4.9 | 225 / 0 / 0 | 318 | 0 | 0 |
| 14 | LAM13 | 150 | 3 | 0 | 3 | 0.01 / 15.3 | 135 / 0 / 0 | 229 | 0 | 0 |
| 15 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 6.9 | 90 / 0 / 0 | 184 | 0 | 0 |
| 16 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 4.9 | 45 / 0 / 0 | 141 | 0 | 0 |

**OK**
