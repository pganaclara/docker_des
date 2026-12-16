# 20261216-162625-reads-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **54.3 ms** (sd 5.5, 42.8 .. 66.5); first row at 5.2; zero tests 57.7; per event, records included, 55.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 11.10 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.45 / 1.0 | 135 / 0 / 0 | 162 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.59 / 1.1 | 135 / 0 / 0 | 162 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 9.82 / 20.5 | 3420 / 0 / 0 | 1098 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.69 / 1.5 | 180 / 0 / 0 | 158 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.89 / 2.4 | 225 / 0 / 0 | 205 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 30.58 / 19.5 | 8955 / 0 / 0 | 499 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 25.18 / 6.3 | 5670 / 0 / 0 | 188 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 30.52 / 4.3 | 7245 / 0 / 0 | 144 | 0 | 0 |

**OK**
