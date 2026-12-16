# 20261216-102421-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 7 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 29 signed records checked
- step: **11.0 ms** (sd 1.8, 8.9 .. 18.3); first row at 2.2; zero tests 6.6; per event, records included, 11.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.37 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 33 | 0 | 0 |
| 1 | Monolithic | 45 | 7 | 0 | 7 | 0.01 / 9.6 | 203 / 0 / 0 | 262 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
