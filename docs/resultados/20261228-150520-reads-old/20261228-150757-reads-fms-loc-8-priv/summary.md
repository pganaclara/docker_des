# 20261228-150757-reads-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **206.8 ms** (sd 54.7, 83.9 .. 314.8); first row at 8.4; zero tests 62.0; per event, records included, 439.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.68 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 2.19 / 2.3 | 6 / 129 / 0 | 141 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 2.66 / 3.0 | 6 / 129 / 0 | 140 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 66.30 / 25.1 | 152 / 3268 / 0 | 1085 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 4.25 / 3.0 | 8 / 172 / 0 | 140 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 3.68 / 5.5 | 10 / 215 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 158.02 / 24.6 | 398 / 8557 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 139.11 / 7.3 | 252 / 5418 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 160.41 / 4.5 | 322 / 6923 / 0 | 139 | 0 | 0 |

**OK**
