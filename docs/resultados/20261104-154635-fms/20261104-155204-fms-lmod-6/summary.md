# 20261104-155204-fms-lmod-6

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 6 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 270 signed records checked
- step: **207.0 ms** (sd 19.4, 188.1 .. 310.3); candidates 29.8 | re-randomizing 67.4 | sums 65.9 | parts and zero tests 49.9 (testing 44.0)
- emulation: none (this machine)
- between events, this machine: 0.98 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2140 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 13.6 / 18.9 / 30.1 | 1343 | 0 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 5.2 / 16.2 / 30.4 | 1086 | 0 | 0 |
| 3 | S3 | 21 | 63 | 6 | 64 | 6.1 / 17.9 / 31.0 | 1128 | 0 | 0 |
| 4 | S4 | 44 | 165 | 8 | 165 | 20.7 / 26.2 / 31.3 | 1562 | 0 | 0 |
| 5 | S5 | 44 | 165 | 8 | 165 | 20.2 / 26.7 / 31.2 | 1560 | 0 | 0 |
| 6 | S6 | 164 | 717 | 11 | 720 | 81.0 / 23.0 / 31.4 | 4024 | 0 | 0 |

**OK**
