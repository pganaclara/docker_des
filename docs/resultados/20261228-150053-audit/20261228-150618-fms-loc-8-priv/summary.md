# 20261228-150618-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **88.8 ms** (sd 13.2, 67.0 .. 134.8); first row at 9.6; zero tests 75.2; per event, records included, 365.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.77 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.42 / 1.3 | 6 / 129 / 0 | 138 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.46 / 1.4 | 6 / 129 / 0 | 136 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 15.00 / 23.2 | 152 / 3268 / 0 | 1082 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.92 / 2.5 | 8 / 172 / 0 | 137 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 1.17 / 6.0 | 10 / 215 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 46.95 / 28.8 | 398 / 8557 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 36.20 / 9.2 | 252 / 5418 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 41.09 / 5.8 | 322 / 6923 / 0 | 141 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 8: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
