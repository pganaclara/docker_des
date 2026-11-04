# 20261104-155947-fms-lmod-6

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 6 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 270 signed records checked
- step: **219.2 ms** (sd 33.9, 199.3 .. 368.5); candidates 30.9 | re-randomizing 73.6 | sums 67.9 | parts and zero tests 52.0 (testing 45.9)
- emulation: none (this machine)
- between events, this machine: 1.03 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2141 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 14.2 / 20.3 / 31.8 | 1345 | 0 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 6.0 / 19.0 / 31.2 | 1084 | 0 | 0 |
| 3 | S3 | 21 | 63 | 6 | 64 | 7.1 / 19.2 / 30.8 | 1130 | 0 | 0 |
| 4 | S4 | 44 | 165 | 8 | 165 | 21.7 / 28.6 / 31.9 | 1564 | 0 | 0 |
| 5 | S5 | 44 | 165 | 8 | 165 | 22.0 / 27.6 / 32.3 | 1562 | 0 | 0 |
| 6 | S6 | 164 | 717 | 11 | 720 | 85.4 / 24.4 / 32.4 | 4026 | 0 | 0 |

**OK**
