# 20261104-163346-plan-fms-red-7

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- planner: 500 steps; decisions **PASS** (501 checked); 3507 signed records checked
- step: **117.6 ms** (sd 11.3, 104.1 .. 208.3); candidates 8.4 | re-randomizing 9.9 | sums 37.3 | parts and zero tests 63.1 (testing 55.8)
- emulation: none (this machine)
- between events, this machine: 0.23 s; ESP32-S3 estimate: 33.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 11031 | 0 | 0 |
| 1 | S0_red | 2 | 23 | 2 | 24 | 0.0 / 3.8 / 35.8 | 10520 | 0 | 0 |
| 2 | S1_red | 2 | 23 | 2 | 24 | 0.0 / 3.9 / 36.1 | 10522 | 0 | 0 |
| 3 | S2_red | 3 | 27 | 3 | 28 | 0.6 / 8.5 / 36.1 | 10522 | 0 | 0 |
| 4 | S3_red | 4 | 30 | 4 | 31 | 0.8 / 12.9 / 36.4 | 10519 | 0 | 0 |
| 5 | S4_red | 6 | 49 | 6 | 49 | 2.3 / 23.4 / 36.4 | 11521 | 0 | 0 |
| 6 | S5_red | 7 | 61 | 8 | 61 | 5.4 / 28.8 / 36.6 | 12523 | 0 | 0 |
| 7 | S6_red | 13 | 134 | 11 | 137 | 8.8 / 27.8 / 36.7 | 16525 | 0 | 0 |

**OK**
