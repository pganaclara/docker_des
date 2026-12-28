# 20261228-133715-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **59.2 ms** (sd 6.7, 47.7 .. 78.7); first row at 6.8; zero tests 51.7; per event, records included, 267.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.67 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 388 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.31 / 0.6 | 6 / 129 / 0 | 142 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.36 / 0.7 | 6 / 129 / 0 | 140 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 8.35 / 19.0 | 152 / 3268 / 0 | 1109 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.54 / 1.6 | 8 / 172 / 0 | 141 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.07 / 3.6 | 10 / 215 / 0 | 188 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 30.69 / 19.9 | 398 / 8557 / 0 | 508 | 9 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 24.64 / 5.6 | 252 / 5418 / 0 | 186 | 2 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 28.85 / 3.5 | 322 / 6923 / 0 | 141 | 1 | 0 |

**OK**
