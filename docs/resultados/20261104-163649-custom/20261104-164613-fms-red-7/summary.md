# 20261104-164613-fms-red-7

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **117.8 ms** (sd 7.6, 105.0 .. 140.0); candidates 8.4 | re-randomizing 9.5 | sums 37.6 | parts and zero tests 63.4 (testing 56.3)
- emulation: none (this machine)
- between events, this machine: 0.22 s; ESP32-S3 estimate: 33.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 1008 | 0 | 0 |
| 1 | S0_red | 2 | 23 | 2 | 24 | 0.0 / 3.6 / 35.8 | 949 | 1 | 0 |
| 2 | S1_red | 2 | 23 | 2 | 24 | 0.0 / 4.0 / 35.5 | 947 | 1 | 0 |
| 3 | S2_red | 3 | 27 | 3 | 28 | 0.5 / 8.9 / 36.2 | 950 | 1 | 0 |
| 4 | S3_red | 4 | 30 | 4 | 31 | 0.8 / 12.3 / 36.3 | 949 | 1 | 0 |
| 5 | S4_red | 6 | 49 | 6 | 49 | 2.3 / 24.3 / 36.6 | 1031 | 0 | 0 |
| 6 | S5_red | 7 | 61 | 8 | 61 | 5.5 / 28.3 / 36.4 | 1122 | 1 | 0 |
| 7 | S6_red | 13 | 134 | 11 | 137 | 9.0 / 27.9 / 36.6 | 1478 | 2 | 0 |

**OK**
