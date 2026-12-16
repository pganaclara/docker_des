# 20261216-162707-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **53.9 ms** (sd 2.9, 44.8 .. 64.7); first row at 3.8; zero tests 11.0; per event, records included, 54.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 16.89 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 145 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.35 / 4.8 | 1260 / 0 / 0 | 391 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 40.63 / 8.9 | 12780 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 43.43 / 8.1 | 13860 / 0 / 0 | 227 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
