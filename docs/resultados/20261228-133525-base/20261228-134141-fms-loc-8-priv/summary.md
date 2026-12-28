# 20261228-134141-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **59.2 ms** (sd 7.9, 44.2 .. 85.3); first row at 6.4; zero tests 51.7; per event, records included, 263.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.63 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 385 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.30 / 0.7 | 6 / 129 / 0 | 140 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.41 / 0.9 | 6 / 129 / 0 | 140 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 8.69 / 19.0 | 152 / 3268 / 0 | 1107 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.51 / 1.4 | 8 / 172 / 0 | 141 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.85 / 3.5 | 10 / 215 / 0 | 187 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 31.61 / 19.8 | 398 / 8557 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 23.80 / 5.5 | 252 / 5418 / 0 | 182 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 30.23 / 3.4 | 322 / 6923 / 0 | 142 | 1 | 0 |

**OK**
