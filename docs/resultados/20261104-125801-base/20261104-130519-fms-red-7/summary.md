# 20261104-130519-fms-red-7

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **148.1 ms** (sd 36.0, 118.7 .. 286.3); candidates 9.1 | re-randomizing 12.5 | sums 48.1 | parts and zero tests 79.2 (testing 68.6)
- emulation: none (this machine)
- between events, this machine: 0.30 s; ESP32-S3 estimate: 33.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 1006 | 0 | 0 |
| 1 | S0_red | 2 | 23 | 2 | 24 | 0.0 / 4.6 / 43.5 | 948 | 1 | 0 |
| 2 | S1_red | 2 | 23 | 2 | 24 | 0.0 / 4.5 / 44.3 | 946 | 0 | 0 |
| 3 | S2_red | 3 | 27 | 3 | 28 | 0.6 / 10.8 / 45.1 | 947 | 1 | 0 |
| 4 | S3_red | 4 | 30 | 4 | 31 | 1.0 / 16.8 / 44.5 | 950 | 1 | 0 |
| 5 | S4_red | 6 | 49 | 6 | 49 | 2.7 / 30.9 / 46.0 | 1035 | 1 | 0 |
| 6 | S5_red | 7 | 61 | 8 | 61 | 6.5 / 36.6 / 43.6 | 1125 | 1 | 0 |
| 7 | S6_red | 13 | 134 | 11 | 137 | 10.9 / 36.9 / 46.7 | 1478 | 2 | 0 |

**OK**
