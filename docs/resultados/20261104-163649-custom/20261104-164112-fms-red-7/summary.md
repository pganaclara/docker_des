# 20261104-164112-fms-red-7

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **117.4 ms** (sd 5.0, 109.5 .. 133.7); candidates 8.3 | re-randomizing 9.7 | sums 37.5 | parts and zero tests 62.8 (testing 55.6)
- emulation: none (this machine)
- between events, this machine: 0.22 s; ESP32-S3 estimate: 33.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 1001 | 0 | 0 |
| 1 | S0_red | 2 | 23 | 2 | 24 | 0.0 / 3.8 / 36.0 | 943 | 0 | 0 |
| 2 | S1_red | 2 | 23 | 2 | 24 | 0.0 / 3.8 / 36.0 | 948 | 0 | 0 |
| 3 | S2_red | 3 | 27 | 3 | 28 | 0.6 / 8.2 / 36.2 | 944 | 0 | 0 |
| 4 | S3_red | 4 | 30 | 4 | 31 | 0.8 / 12.6 / 36.4 | 947 | 0 | 0 |
| 5 | S4_red | 6 | 49 | 6 | 49 | 2.2 / 24.0 / 36.3 | 1033 | 0 | 0 |
| 6 | S5_red | 7 | 61 | 8 | 61 | 5.6 / 29.0 / 36.5 | 1122 | 0 | 0 |
| 7 | S6_red | 13 | 134 | 11 | 137 | 9.0 / 27.7 / 37.0 | 1473 | 0 | 0 |

**OK**
