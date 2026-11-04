# 20261104-160537-fms-lmod-4

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 4 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 180 signed records checked
- step: **200.5 ms** (sd 25.0, 163.8 .. 273.0); candidates 29.1 | re-randomizing 67.8 | sums 69.1 | parts and zero tests 41.6 (testing 35.9)
- emulation: none (this machine)
- between events, this machine: 1.01 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1872 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 11.4 / 18.9 / 26.7 | 1346 | 1 | 0 |
| 2 | S2 S3 | 39 | 117 | 7 | 119 | 12.9 / 19.3 / 27.0 | 1345 | 1 | 0 |
| 3 | S4 S5 | 88 | 330 | 8 | 330 | 39.5 / 29.3 / 27.7 | 2266 | 1 | 0 |
| 4 | S6 | 164 | 717 | 11 | 720 | 82.4 / 23.8 / 26.3 | 4028 | 2 | 0 |

**OK**
