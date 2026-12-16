# 20261216-102535-loss10-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **645.6 ms** (sd 519.7, 5.0 .. 1665.5); first row at 36.7; zero tests 8.7; per event, records included, 1003.5 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.32 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 106 | 8 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.03 / 2.7 | 174 / 0 / 0 | 268 | 20 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.03 / 1.8 | 116 / 0 / 0 | 212 | 13 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps; node 2: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
