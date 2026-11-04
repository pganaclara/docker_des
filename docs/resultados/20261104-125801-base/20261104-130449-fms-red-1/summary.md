# 20261104-130449-fms-red-1

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **77.6 ms** (sd 15.6, 65.7 .. 171.8); candidates 12.8 | re-randomizing 5.5 | sums 32.5 | parts and zero tests 25.2 (testing 19.7)
- emulation: none (this machine)
- between events, this machine: 0.36 s; ESP32-S3 estimate: 86.6 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 270 | 0 | 0 |
| 1 | S0_red S1_red S2_red S3_red S4_red S5_red S6_red | 37 | 347 | 15 | 354 | 10.3 / 25.5 / 17.9 | 2396 | 0 | 0 |

**OK**
