# 20261104-191312-fms-red-7

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **134.1 ms** (sd 27.2, 112.4 .. 252.0); candidates 8.9 | re-randomizing 10.8 | sums 43.2 | parts and zero tests 71.7 (testing 60.8)
- emulation: none (this machine)
- between events, this machine: 0.25 s; ESP32-S3 estimate: 33.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 1001 | 0 | 0 |
| 1 | S0_red | 2 | 23 | 2 | 24 | 0.0 / 4.1 / 40.2 | 948 | 0 | 0 |
| 2 | S1_red | 2 | 23 | 2 | 24 | 0.0 / 4.1 / 40.0 | 944 | 0 | 0 |
| 3 | S2_red | 3 | 27 | 3 | 28 | 0.7 / 9.8 / 39.3 | 945 | 0 | 0 |
| 4 | S3_red | 4 | 30 | 4 | 31 | 0.9 / 14.3 / 39.5 | 946 | 0 | 0 |
| 5 | S4_red | 6 | 49 | 6 | 49 | 2.7 / 27.0 / 39.8 | 1032 | 0 | 0 |
| 6 | S5_red | 7 | 61 | 8 | 61 | 5.9 / 33.6 / 40.5 | 1123 | 0 | 0 |
| 7 | S6_red | 13 | 134 | 11 | 137 | 10.6 / 31.9 / 41.9 | 1473 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
