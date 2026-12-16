# 20261216-102749-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 106 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **FAIL** (559 decisions checked over 45 steps); 360 signed records checked
- step: **44.7 ms** (sd 16.2, 24.3 .. 76.0); first row at 3.5; zero tests 83.5; per event, records included, 45.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.78 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 381 | 0 | 1 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 142 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 139 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 23 | 22 | 4 | 26 | 0.06 / 16.8 | 1170 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 143 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.5 | 90 / 0 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 27 | 9 | 8 | 17 | 0.09 / 13.1 | 765 / 0 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 12 | 2 | 3 | 5 | 0.03 / 2.0 | 225 / 0 / 0 | 184 | 0 | 0 |
| 8 | LPD15 | 34 | 1 | 19 | 20 | 0.13 / 0.9 | 900 / 0 / 0 | 139 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 2: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 3: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 4: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 5: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 6: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 7: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 8: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps

**PROBLEMS**: 1 of 45 steps had a decision that differs from the oracle
