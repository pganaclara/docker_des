# 20261104-160902-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **230.4 ms** (sd 7.7, 217.0 .. 248.5); candidates 31.9 | re-randomizing 74.1 | sums 69.7 | parts and zero tests 59.5 (testing 52.9)
- emulation: none (this machine)
- between events, this machine: 1.05 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2236 | 0 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 6.2 / 19.8 / 33.7 | 1081 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 6.6 / 21.0 / 33.9 | 1084 | 1 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 7.2 / 20.5 / 34.1 | 1084 | 1 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 8.4 / 20.2 / 34.2 | 1126 | 1 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 24.1 / 29.7 / 34.8 | 1565 | 1 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 22.3 / 29.7 / 34.5 | 1562 | 1 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 87.3 / 24.1 / 34.7 | 4032 | 2 | 0 |

**OK**
