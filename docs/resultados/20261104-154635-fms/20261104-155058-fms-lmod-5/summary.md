# 20261104-155058-fms-lmod-5

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 5 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 225 signed records checked
- step: **191.2 ms** (sd 6.8, 177.2 .. 209.8); candidates 29.5 | re-randomizing 63.0 | sums 62.4 | parts and zero tests 43.6 (testing 37.0)
- emulation: none (this machine)
- between events, this machine: 0.94 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2005 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 11.1 / 18.1 / 27.2 | 1340 | 0 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 5.2 / 15.9 / 27.2 | 1076 | 0 | 0 |
| 3 | S3 S4 | 65 | 228 | 9 | 229 | 25.4 / 26.2 / 27.1 | 1824 | 0 | 0 |
| 4 | S5 | 44 | 165 | 8 | 165 | 19.1 / 25.0 / 27.8 | 1562 | 0 | 0 |
| 5 | S6 | 164 | 717 | 11 | 720 | 76.5 / 22.2 / 28.0 | 4026 | 0 | 0 |

**OK**
