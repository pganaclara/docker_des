# 20261104-160645-fms-lmod-5

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 5 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 225 signed records checked
- step: **193.8 ms** (sd 9.6, 182.4 .. 232.6); candidates 29.4 | re-randomizing 63.6 | sums 64.8 | parts and zero tests 43.4 (testing 37.2)
- emulation: none (this machine)
- between events, this machine: 0.95 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2008 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 11.1 / 18.6 / 27.0 | 1344 | 1 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 5.3 / 15.3 / 27.6 | 1079 | 1 | 0 |
| 3 | S3 S4 | 65 | 228 | 9 | 229 | 27.2 / 27.4 / 28.0 | 1826 | 1 | 0 |
| 4 | S5 | 44 | 165 | 8 | 165 | 19.4 / 25.6 / 27.2 | 1562 | 1 | 0 |
| 5 | S6 | 164 | 717 | 11 | 720 | 78.3 / 22.5 / 27.5 | 4024 | 0 | 0 |

**OK**
