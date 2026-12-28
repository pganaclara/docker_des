# 20261228-150923-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **45.3 ms** (sd 0.9, 43.6 .. 48.4); first row at 3.1; zero tests 9.2; per event, records included, 347.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.94 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 2.71 / 4.2 | 56 / 1204 / 0 | 370 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 34.03 / 7.5 | 568 / 12212 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 36.99 / 6.7 | 616 / 13244 / 0 | 227 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
