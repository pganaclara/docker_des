# 20261228-150109-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **70.1 ms** (sd 15.9, 45.8 .. 101.6); first row at 5.2; zero tests 16.2; per event, records included, 400.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.91 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 4.07 / 7.1 | 56 / 1204 / 0 | 370 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 47.33 / 9.4 | 568 / 12212 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 50.44 / 7.9 | 616 / 13244 / 0 | 227 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
