# 20261104-154956-fms-lmod-4

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 4 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 180 signed records checked
- step: **177.2 ms** (sd 9.4, 166.1 .. 213.8); candidates 28.5 | re-randomizing 57.8 | sums 61.5 | parts and zero tests 36.9 (testing 30.4)
- emulation: none (this machine)
- between events, this machine: 0.92 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1869 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 10.2 / 16.5 / 23.3 | 1342 | 0 | 0 |
| 2 | S2 S3 | 39 | 117 | 7 | 119 | 11.2 / 17.0 / 22.8 | 1342 | 0 | 0 |
| 3 | S4 S5 | 88 | 330 | 8 | 330 | 34.3 / 25.0 / 23.6 | 2264 | 0 | 0 |
| 4 | S6 | 164 | 717 | 11 | 720 | 72.6 / 21.5 / 23.6 | 4025 | 0 | 0 |

**OK**
