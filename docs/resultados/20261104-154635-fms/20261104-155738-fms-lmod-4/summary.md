# 20261104-155738-fms-lmod-4

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 4 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 180 signed records checked
- step: **181.2 ms** (sd 15.3, 165.9 .. 232.5); candidates 28.9 | re-randomizing 58.6 | sums 63.0 | parts and zero tests 38.6 (testing 32.0)
- emulation: none (this machine)
- between events, this machine: 0.92 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1867 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 10.5 / 17.4 / 23.4 | 1340 | 0 | 0 |
| 2 | S2 S3 | 39 | 117 | 7 | 119 | 11.3 / 17.0 / 23.5 | 1341 | 0 | 0 |
| 3 | S4 S5 | 88 | 330 | 8 | 330 | 35.1 / 25.8 / 24.0 | 2265 | 0 | 0 |
| 4 | S6 | 164 | 717 | 11 | 720 | 73.5 / 21.9 / 24.7 | 4027 | 0 | 0 |

**OK**
