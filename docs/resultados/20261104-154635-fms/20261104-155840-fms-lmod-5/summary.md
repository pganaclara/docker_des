# 20261104-155840-fms-lmod-5

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 5 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 225 signed records checked
- step: **199.6 ms** (sd 24.1, 180.2 .. 331.9); candidates 29.7 | re-randomizing 65.6 | sums 66.8 | parts and zero tests 44.7 (testing 38.2)
- emulation: none (this machine)
- between events, this machine: 0.98 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2007 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 12.6 / 20.0 / 28.0 | 1346 | 1 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 5.5 / 17.1 / 27.7 | 1086 | 1 | 0 |
| 3 | S3 S4 | 65 | 228 | 9 | 229 | 28.2 / 27.6 / 29.2 | 1825 | 0 | 0 |
| 4 | S5 | 44 | 165 | 8 | 165 | 20.0 / 26.7 / 28.5 | 1562 | 1 | 0 |
| 5 | S6 | 164 | 717 | 11 | 720 | 80.5 / 23.3 / 27.9 | 4030 | 2 | 0 |

**OK**
