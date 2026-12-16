# 20261216-162658-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **8.2 ms** (sd 8.4, 5.3 .. 41.8); first row at 0.6; zero tests 10.2; per event, records included, 8.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.22 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 3.1 | 174 / 0 / 0 | 234 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 1.6 | 87 / 0 / 0 | 147 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps; node 2: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
