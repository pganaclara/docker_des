# 20261202-103800-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **FAIL** (171 decisions checked over 29 steps); 58 signed records checked
- step: **7.8 ms** (sd 1.4, 6.3 .. 10.6); first row at 1.2; zero tests 6.5; per event, records included, 10.3 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.08 s here; ESP32-S3 estimate 28.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 65 | 0 | 1 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 4 | 0.01 / 5.0 | 116 / 0 / 0 | 176 | 0 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 3 | 0.01 / 3.8 | 87 / 0 / 0 | 147 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 28 of 29 steps entirely, 29 records, 1 deviations, 0 gaps; node 2: 28 of 29 steps entirely, 29 records, 1 deviations, 0 gaps

**PROBLEMS**: 1 of 29 steps had a decision that differs from the oracle
