# 20261216-163649-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 538 states, 39 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **53.3 ms** (sd 4.8, 43.8 .. 66.8); first row at 5.0; zero tests 57.4; per event, records included, 54.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 11.53 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 39 tested | — | 0 | — | — | 383 | 0 | 0 |
| 1 | LC10 | 2 | 1 | 0 | 3 | 0.43 / 0.8 | 135 / 0 / 0 | 160 | 1 | 0 |
| 2 | LC22 | 2 | 1 | 0 | 3 | 0.51 / 0.6 | 135 / 0 / 0 | 162 | 1 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 | 54 | 22 | 0 | 76 | 9.23 / 20.8 | 3420 / 0 / 0 | 1118 | 22 | 0 |
| 4 | LMill4 | 3 | 1 | 0 | 4 | 0.66 / 1.2 | 180 / 0 / 0 | 161 | 1 | 0 |
| 5 | LLathe6 | 3 | 2 | 0 | 5 | 0.76 / 2.8 | 225 / 0 / 0 | 205 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 | 190 | 9 | 0 | 199 | 29.98 / 19.4 | 8955 / 0 / 0 | 497 | 0 | 0 |
| 7 | LC314 | 124 | 2 | 0 | 126 | 24.62 / 6.3 | 5670 / 0 / 0 | 194 | 2 | 0 |
| 8 | LPD15 | 160 | 1 | 0 | 161 | 30.57 / 4.3 | 7245 / 0 / 0 | 143 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 8: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
