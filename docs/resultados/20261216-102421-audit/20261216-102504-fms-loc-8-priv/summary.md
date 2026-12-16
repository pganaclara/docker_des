# 20261216-102504-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **47.4 ms** (sd 9.4, 31.9 .. 67.0); first row at 5.5; zero tests 77.6; per event, records included, 48.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 4.89 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.56 / 0.8 | 135 / 0 / 0 | 145 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.61 / 0.8 | 135 / 0 / 0 | 147 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 49 | 6.39 / 17.4 | 2205 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 1.09 / 1.2 | 180 / 0 / 0 | 147 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.72 / 2.6 | 225 / 0 / 0 | 188 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 44 | 9.73 / 12.4 | 1980 / 0 / 0 | 499 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 17 | 3.30 / 2.5 | 765 / 0 / 0 | 189 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 54 | 13.38 / 0.9 | 2430 / 0 / 0 | 140 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 8: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
