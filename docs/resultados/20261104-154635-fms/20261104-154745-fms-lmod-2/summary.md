# 20261104-154745-fms-lmod-2

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **179.9 ms** (sd 8.8, 171.4 .. 206.5); candidates 39.4 | re-randomizing 46.5 | sums 70.9 | parts and zero tests 23.4 (testing 18.8)
- emulation: none (this machine)
- between events, this machine: 1.08 s; ESP32-S3 estimate: 257.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1683 | 0 | 0 |
| 1 | S0 S1 S2 S3 | 75 | 233 | 9 | 237 | 17.4 / 16.3 / 16.2 | 1870 | 0 | 0 |
| 2 | S4 S5 S6 | 252 | 1047 | 11 | 1050 | 91.4 / 24.5 / 16.2 | 5477 | 0 | 0 |

**OK**
