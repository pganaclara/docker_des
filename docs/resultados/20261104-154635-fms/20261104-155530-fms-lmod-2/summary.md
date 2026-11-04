# 20261104-155530-fms-lmod-2

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **171.7 ms** (sd 15.2, 165.6 .. 260.7); candidates 38.5 | re-randomizing 45.4 | sums 65.4 | parts and zero tests 22.8 (testing 18.3)
- emulation: none (this machine)
- between events, this machine: 1.04 s; ESP32-S3 estimate: 257.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1685 | 0 | 0 |
| 1 | S0 S1 S2 S3 | 75 | 233 | 9 | 237 | 16.7 / 15.8 / 15.7 | 1872 | 1 | 0 |
| 2 | S4 S5 S6 | 252 | 1047 | 11 | 1050 | 85.4 / 22.4 / 15.6 | 5480 | 2 | 0 |

**OK**
