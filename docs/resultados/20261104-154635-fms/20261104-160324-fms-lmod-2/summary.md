# 20261104-160324-fms-lmod-2

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **178.5 ms** (sd 13.4, 170.5 .. 242.7); candidates 39.6 | re-randomizing 47.1 | sums 68.1 | parts and zero tests 23.9 (testing 19.3)
- emulation: none (this machine)
- between events, this machine: 1.08 s; ESP32-S3 estimate: 257.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1685 | 0 | 0 |
| 1 | S0 S1 S2 S3 | 75 | 233 | 9 | 237 | 17.5 / 16.6 / 16.5 | 1874 | 1 | 0 |
| 2 | S4 S5 S6 | 252 | 1047 | 11 | 1050 | 89.0 / 23.3 / 16.2 | 5480 | 2 | 0 |

**OK**
