# 20261216-162500-reads-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **56.7 ms** (sd 6.0, 48.6 .. 76.5); first row at 5.4; zero tests 56.7; per event, records included, 57.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 11.96 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 385 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.40 / 0.7 | 135 / 0 / 0 | 163 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.66 / 0.9 | 135 / 0 / 0 | 161 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 11.33 / 22.0 | 3420 / 0 / 0 | 1117 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.66 / 1.3 | 180 / 0 / 0 | 163 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.00 / 2.7 | 225 / 0 / 0 | 208 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 32.71 / 20.1 | 8955 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 26.91 / 6.8 | 5670 / 0 / 0 | 189 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 30.10 / 3.9 | 7245 / 0 / 0 | 143 | 1 | 0 |

**OK**
