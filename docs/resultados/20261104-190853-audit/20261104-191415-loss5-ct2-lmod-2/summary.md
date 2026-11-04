# 20261104-191415-loss5-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **1417.1 ms** (sd 1055.3, 29.5 .. 4050.0); candidates 270.6 | re-randomizing 6.9 | sums 334.2 | parts and zero tests 806.0 (testing 15.2)
- emulation: none (this machine); 5 % of the frames dropped
- between events, this machine: 0.09 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 272 | 15 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 2.9 / 12.7 / 12.1 | 440 | 18 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 5.6 / 11.1 / 13.5 | 503 | 33 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps; node 2: 29 of 29 steps entirely, 29 records, 0 deviations, 0 gaps

**OK**
