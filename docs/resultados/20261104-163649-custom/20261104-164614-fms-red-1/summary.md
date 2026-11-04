# 20261104-164614-fms-red-1

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **69.8 ms** (sd 7.4, 63.8 .. 106.9); candidates 12.6 | re-randomizing 5.3 | sums 28.3 | parts and zero tests 22.0 (testing 17.1)
- emulation: none (this machine)
- between events, this machine: 0.33 s; ESP32-S3 estimate: 86.6 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 270 | 0 | 0 |
| 1 | S0_red S1_red S2_red S3_red S4_red S5_red S6_red | 37 | 347 | 15 | 354 | 9.7 / 22.0 / 15.4 | 2396 | 0 | 0 |

**OK**
