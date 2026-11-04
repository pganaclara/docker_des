# 20261104-160751-fms-lmod-6

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 6 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 270 signed records checked
- step: **218.2 ms** (sd 18.9, 199.7 .. 307.6); candidates 30.7 | re-randomizing 70.9 | sums 70.9 | parts and zero tests 51.7 (testing 45.7)
- emulation: none (this machine)
- between events, this machine: 1.02 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2143 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 13.8 / 20.3 / 31.4 | 1343 | 0 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 5.6 / 17.6 / 31.3 | 1088 | 1 | 0 |
| 3 | S3 | 21 | 63 | 6 | 64 | 6.8 / 18.8 / 31.4 | 1132 | 1 | 0 |
| 4 | S4 | 44 | 165 | 8 | 165 | 21.7 / 28.7 / 31.5 | 1565 | 1 | 0 |
| 5 | S5 | 44 | 165 | 8 | 165 | 22.1 / 27.8 / 31.9 | 1562 | 0 | 0 |
| 6 | S6 | 164 | 717 | 11 | 720 | 87.7 / 24.0 / 31.7 | 4028 | 0 | 0 |

**OK**
