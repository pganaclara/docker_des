# 20261104-190853-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 74 candidates, 7 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 29 signed records checked
- step: **22.7 ms** (sd 3.9, 19.9 .. 36.1); candidates 2.8 | re-randomizing 5.6 | sums 1.5 | parts and zero tests 10.9 (testing 7.8)
- emulation: none (this machine)
- between events, this machine: 0.08 s; ESP32-S3 estimate: 19.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 45 | — | — | 45 Enc(0) | — | 202 | 0 | 0 |
| 1 | Monolithic | 45 | 74 | 7 | 81 | 3.8 / 0.9 / 6.9 | 515 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
