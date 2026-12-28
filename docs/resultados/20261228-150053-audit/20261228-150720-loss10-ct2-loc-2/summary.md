# 20261228-150720-loss10-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **407.3 ms** (sd 449.5, 4.7 .. 1336.3); first row at 74.3; zero tests 8.3; per event, records included, 723.5 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.21 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 99 | 7 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 3.6 | 174 / 0 / 0 | 276 | 17 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 2.0 | 87 / 0 / 0 | 190 | 8 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps; node 2: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
