# 20261216-162328-reads-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **66.7 ms** (sd 10.9, 51.3 .. 106.9); first row at 5.0; zero tests 63.6; per event, records included, 67.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 12.79 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 383 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.41 / 0.8 | 135 / 0 / 0 | 165 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.70 / 0.9 | 135 / 0 / 0 | 163 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 11.12 / 21.3 | 3420 / 0 / 0 | 1100 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 1.15 / 1.2 | 180 / 0 / 0 | 162 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.04 / 2.7 | 225 / 0 / 0 | 207 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 40.26 / 21.5 | 8955 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 29.34 / 7.7 | 5670 / 0 / 0 | 190 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 37.26 / 4.4 | 7245 / 0 / 0 | 143 | 0 | 0 |

**OK**
