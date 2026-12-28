# 20261228-151405-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **FAIL** (559 decisions checked over 45 steps); 360 signed records checked
- step: **29.1 ms** (sd 10.3, 20.2 .. 52.3); first row at 3.1; zero tests 50.2; per event, records included, 30.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.13 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 380 | 0 | 1 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 139 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 139 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 17.4 | 990 / 0 / 0 | 1081 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 139 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.3 | 90 / 0 / 0 | 181 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 18.9 | 405 / 0 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.01 / 6.7 | 90 / 0 / 0 | 185 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 3.9 | 45 / 0 / 0 | 141 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 2: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 3: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 4: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 5: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 6: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 7: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 8: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps

**PROBLEMS**: 1 of 45 steps had a decision that differs from the oracle
