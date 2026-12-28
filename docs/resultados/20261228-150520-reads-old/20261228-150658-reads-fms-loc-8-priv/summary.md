# 20261228-150658-reads-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **198.2 ms** (sd 44.4, 76.1 .. 268.7); first row at 7.1; zero tests 56.1; per event, records included, 407.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.59 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 380 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 2.32 / 2.2 | 6 / 129 / 0 | 137 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 3.25 / 2.6 | 6 / 129 / 0 | 137 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 64.19 / 20.5 | 152 / 3268 / 0 | 1082 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 4.92 / 2.3 | 8 / 172 / 0 | 137 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 3.33 / 5.8 | 10 / 215 / 0 | 183 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 146.03 / 20.6 | 398 / 8557 / 0 | 496 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 126.74 / 5.9 | 252 / 5418 / 0 | 181 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 155.70 / 3.7 | 322 / 6923 / 0 | 139 | 0 | 0 |

**OK**
