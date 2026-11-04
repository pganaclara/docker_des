# 20261104-162216-plan-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- planner: 500 steps; decisions **PASS** (501 checked); 3507 signed records checked
- step: **233.2 ms** (sd 24.4, 209.3 .. 416.5); candidates 31.8 | re-randomizing 75.3 | sums 70.4 | parts and zero tests 60.3 (testing 53.3)
- emulation: none (this machine)
- between events, this machine: 1.07 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 25035 | 0 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 6.1 / 19.9 / 34.4 | 12120 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 6.7 / 20.9 / 34.7 | 12118 | 0 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 7.0 / 20.9 / 34.7 | 12130 | 0 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 8.4 / 19.8 / 34.9 | 12611 | 0 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 23.6 / 29.6 / 35.0 | 17555 | 0 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 22.3 / 29.7 / 35.2 | 17555 | 0 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 87.9 / 24.4 / 35.3 | 45523 | 0 | 0 |

**OK**
