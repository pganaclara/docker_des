# 20261104-164114-fms-red-1

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **66.9 ms** (sd 2.1, 63.7 .. 75.8); candidates 12.4 | re-randomizing 4.8 | sums 26.9 | parts and zero tests 21.3 (testing 16.4)
- emulation: none (this machine)
- between events, this machine: 0.31 s; ESP32-S3 estimate: 86.6 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 270 | 0 | 0 |
| 1 | S0_red S1_red S2_red S3_red S4_red S5_red S6_red | 37 | 347 | 15 | 354 | 9.0 / 21.1 / 14.8 | 2396 | 0 | 0 |

**OK**
