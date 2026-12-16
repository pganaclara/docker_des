# 20261216-164228-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **FAIL** (559 decisions checked over 45 steps); 360 signed records checked
- step: **37.1 ms** (sd 11.2, 26.2 .. 65.3); first row at 4.1; zero tests 64.8; per event, records included, 37.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.35 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 382 | 0 | 1 |
| 1 | LC10 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 141 | 0 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 140 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 22 | 0.01 / 19.5 | 990 / 0 / 0 | 1083 | 0 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 45 / 0 / 0 | 140 | 0 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 2 | 0.01 / 1.7 | 90 / 0 / 0 | 184 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 9 | 0.01 / 22.6 | 405 / 0 / 0 | 498 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 2 | 0.03 / 8.0 | 90 / 0 / 0 | 183 | 0 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 1 | 0.01 / 5.2 | 45 / 0 / 0 | 142 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 2: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 3: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 4: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 5: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 6: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 7: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps; node 8: 44 of 45 steps entirely, 45 records, 1 deviations, 0 gaps

**PROBLEMS**: 1 of 45 steps had a decision that differs from the oracle
