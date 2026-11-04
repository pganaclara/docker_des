# 20261104-190929-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **104.4 ms** (sd 14.5, 91.8 .. 158.4); candidates 21.8 | re-randomizing 27.3 | sums 31.3 | parts and zero tests 18.5 (testing 14.5)
- emulation: none (this machine)
- between events, this machine: 0.60 s; ESP32-S3 estimate: 141.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 981 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 2.0 / 7.6 / 12.6 | 766 | 1 | 0 |
| 2 | S1 | 167 | 572 | 10 | 579 | 53.7 / 8.4 / 12.6 | 3186 | 1 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
