# 20261104-155311-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **228.5 ms** (sd 24.3, 210.8 .. 318.1); candidates 31.3 | re-randomizing 74.1 | sums 68.0 | parts and zero tests 59.7 (testing 52.9)
- emulation: none (this machine)
- between events, this machine: 1.03 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2233 | 0 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 6.2 / 19.4 / 33.7 | 1081 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 6.5 / 20.9 / 34.5 | 1083 | 0 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 7.1 / 20.2 / 33.9 | 1086 | 0 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 8.4 / 19.8 / 34.3 | 1128 | 0 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 23.5 / 30.2 / 34.5 | 1563 | 0 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 22.5 / 28.9 / 34.7 | 1560 | 0 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 85.0 / 24.0 / 34.9 | 4026 | 0 | 0 |

**OK**
