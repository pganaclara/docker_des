# 20261104-190910-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **35.5 ms** (sd 11.5, 26.1 .. 74.9); candidates 2.2 | re-randomizing 5.0 | sums 13.3 | parts and zero tests 14.8 (testing 11.5)
- emulation: none (this machine)
- between events, this machine: 0.06 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 209 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 2.4 / 9.4 / 9.5 | 378 | 1 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 5.1 / 9.4 / 9.4 | 434 | 1 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps; node 2: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
