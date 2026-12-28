# 20261228-135004-fms-loc-16

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **33.0 ms** (sd 14.2, 21.8 .. 66.4); first row at 7.8; zero tests 168.5; per event, records included, 34.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.98 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 758 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 140 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 140 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.00 / 0.5 | 45 / 0 / 0 | 138 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 137 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.00 / 0.5 | 45 / 0 / 0 | 139 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 1.1 | 90 / 0 / 0 | 184 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.2 | 90 / 0 / 0 | 182 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 1.9 | 135 / 0 / 0 | 228 | 0 | 0 |
| 9 | LRobot8 | 37 | 5 | 0 | 5 | 0.01 / 9.4 | 225 / 0 / 0 | 320 | 0 | 0 |
| 10 | LAM9 | 37 | 3 | 0 | 3 | 0.01 / 7.3 | 135 / 0 / 0 | 228 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.00 / 5.7 | 225 / 0 / 0 | 320 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.00 / 3.1 | 135 / 0 / 0 | 231 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.00 / 4.9 | 225 / 0 / 0 | 319 | 0 | 0 |
| 14 | LAM13 | 150 | 3 | 0 | 3 | 0.01 / 16.0 | 135 / 0 / 0 | 229 | 0 | 0 |
| 15 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 7.3 | 90 / 0 / 0 | 181 | 0 | 0 |
| 16 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 5.2 | 45 / 0 / 0 | 137 | 0 | 0 |

**OK**
