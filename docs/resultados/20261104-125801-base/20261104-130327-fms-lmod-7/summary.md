# 20261104-130327-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **255.8 ms** (sd 63.4, 224.6 .. 614.3); candidates 32.9 | re-randomizing 82.9 | sums 77.3 | parts and zero tests 65.4 (testing 57.3)
- emulation: none (this machine)
- between events, this machine: 1.19 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2235 | 0 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 6.7 / 21.8 / 36.6 | 1104 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 7.1 / 22.8 / 37.7 | 1105 | 0 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 7.7 / 23.1 / 37.4 | 1107 | 0 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 8.9 / 22.3 / 37.2 | 1152 | 0 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 25.7 / 33.1 / 38.6 | 1572 | 0 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 25.4 / 31.8 / 37.9 | 1574 | 0 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 95.4 / 27.6 / 39.2 | 4027 | 0 | 0 |

**OK**
