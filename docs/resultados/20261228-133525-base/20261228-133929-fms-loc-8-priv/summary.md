# 20261228-133929-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **69.5 ms** (sd 12.5, 47.4 .. 101.1); first row at 7.8; zero tests 67.1; per event, records included, 312.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.83 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.34 / 0.9 | 6 / 129 / 0 | 140 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.40 / 0.8 | 6 / 129 / 0 | 140 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 10.83 / 20.9 | 152 / 3268 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.96 / 1.1 | 8 / 172 / 0 | 141 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.73 / 4.3 | 10 / 215 / 0 | 182 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 37.02 / 21.5 | 398 / 8557 / 0 | 499 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 27.22 / 6.0 | 252 / 5418 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 35.23 / 4.3 | 322 / 6923 / 0 | 138 | 0 | 0 |

**OK**
