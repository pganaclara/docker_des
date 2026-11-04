# 20261104-160432-fms-lmod-3

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 3 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 135 signed records checked
- step: **174.9 ms** (sd 26.8, 160.7 .. 321.3); candidates 34.7 | re-randomizing 53.6 | sums 68.3 | parts and zero tests 27.9 (testing 23.5)
- emulation: none (this machine)
- between events, this machine: 1.01 s; ESP32-S3 estimate: 216.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1775 | 0 | 0 |
| 1 | S0 S1 S2 | 54 | 170 | 8 | 173 | 14.4 / 17.3 / 18.9 | 1561 | 0 | 0 |
| 2 | S3 S4 | 65 | 228 | 9 | 229 | 22.1 / 24.2 / 18.8 | 1826 | 1 | 0 |
| 3 | S5 S6 | 208 | 882 | 11 | 885 | 85.0 / 22.7 / 18.9 | 4773 | 0 | 0 |

**OK**
