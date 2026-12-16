# 20261216-102742-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **FAIL** (171 decisions checked over 29 steps); 58 signed records checked
- step: **9.2 ms** (sd 9.1, 5.1 .. 42.5); first row at 2.0; zero tests 9.4; per event, records included, 9.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.33 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 65 | 0 | 1 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.03 / 2.9 | 174 / 0 / 0 | 205 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.02 / 1.8 | 116 / 0 / 0 | 147 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 28 of 29 steps entirely, 29 records, 1 deviations, 0 gaps; node 2: 28 of 29 steps entirely, 29 records, 1 deviations, 0 gaps

**PROBLEMS**: 1 of 29 steps had a decision that differs from the oracle
