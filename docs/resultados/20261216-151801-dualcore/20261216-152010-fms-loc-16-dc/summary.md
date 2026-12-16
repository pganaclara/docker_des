# 20261216-152010-fms-loc-16-dc

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 16 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 720 signed records checked
- step: **39.1 ms** (sd 4.3, 31.7 .. 55.5); first row at 10.1; zero tests 337.6; per event, records included, 40.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.30 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 761 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 143 | 0 | 0 |
| 2 | LRobot1 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 143 | 0 | 0 |
| 3 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 140 | 0 | 0 |
| 4 | LRobot3 | 2 | 1 | 0 | 1 | 0.01 / 1.2 | 45 / 0 / 0 | 142 | 0 | 0 |
| 5 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.9 | 45 / 0 / 0 | 141 | 0 | 0 |
| 6 | LRobot5 | 3 | 2 | 0 | 2 | 0.01 / 2.1 | 90 / 0 / 0 | 183 | 0 | 0 |
| 7 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 2.0 | 90 / 0 / 0 | 184 | 0 | 0 |
| 8 | LRobot7 | 4 | 3 | 0 | 3 | 0.01 / 3.0 | 135 / 0 / 0 | 231 | 0 | 0 |
| 9 | LRobot8 | 37 | 5 | 0 | 5 | 0.01 / 16.0 | 225 / 0 / 0 | 324 | 0 | 0 |
| 10 | LAM9 | 37 | 3 | 0 | 3 | 0.01 / 12.2 | 135 / 0 / 0 | 231 | 0 | 0 |
| 11 | LRobot10 | 3 | 5 | 0 | 5 | 0.01 / 7.0 | 225 / 0 / 0 | 319 | 0 | 0 |
| 12 | LAM11 | 3 | 3 | 0 | 3 | 0.01 / 6.0 | 135 / 0 / 0 | 230 | 0 | 0 |
| 13 | LRobot12 | 3 | 5 | 0 | 5 | 0.01 / 7.9 | 225 / 0 / 0 | 320 | 0 | 0 |
| 14 | LAM13 | 150 | 3 | 0 | 3 | 0.01 / 23.0 | 135 / 0 / 0 | 227 | 0 | 0 |
| 15 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 11.1 | 90 / 0 / 0 | 189 | 0 | 0 |
| 16 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 8.3 | 45 / 0 / 0 | 142 | 0 | 0 |

**OK**
