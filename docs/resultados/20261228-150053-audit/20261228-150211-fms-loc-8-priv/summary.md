# 20261228-150211-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **71.8 ms** (sd 9.7, 55.5 .. 102.3); first row at 8.2; zero tests 70.4; per event, records included, 303.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.11 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 385 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.36 / 1.0 | 6 / 129 / 0 | 138 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.76 / 1.5 | 6 / 129 / 0 | 142 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 14.19 / 22.7 | 152 / 3268 / 0 | 1108 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.97 / 2.0 | 8 / 172 / 0 | 141 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.35 / 4.9 | 10 / 215 / 0 | 186 | 2 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 34.97 / 24.7 | 398 / 8557 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 30.99 / 7.7 | 252 / 5418 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 35.48 / 4.1 | 322 / 6923 / 0 | 142 | 1 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 8: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
