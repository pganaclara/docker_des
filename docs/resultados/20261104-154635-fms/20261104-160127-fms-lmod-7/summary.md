# 20261104-160127-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **245.9 ms** (sd 37.2, 214.8 .. 386.9); candidates 32.5 | re-randomizing 80.5 | sums 73.7 | parts and zero tests 63.4 (testing 55.9)
- emulation: none (this machine)
- between events, this machine: 1.11 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2233 | 0 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 6.8 / 20.6 / 35.9 | 1098 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 6.8 / 21.8 / 35.8 | 1095 | 0 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 7.5 / 22.0 / 36.4 | 1100 | 0 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 8.7 / 21.5 / 36.3 | 1137 | 0 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 25.2 / 31.4 / 36.3 | 1562 | 0 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 23.8 / 31.0 / 37.0 | 1565 | 0 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 92.2 / 26.0 / 37.3 | 4029 | 0 | 0 |

**OK**
