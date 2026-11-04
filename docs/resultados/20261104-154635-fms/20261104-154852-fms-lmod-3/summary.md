# 20261104-154852-fms-lmod-3

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 3 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 135 signed records checked
- step: **167.8 ms** (sd 7.3, 161.3 .. 206.7); candidates 34.4 | re-randomizing 50.7 | sums 65.6 | parts and zero tests 26.0 (testing 21.6)
- emulation: none (this machine)
- between events, this machine: 0.99 s; ESP32-S3 estimate: 216.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1775 | 0 | 0 |
| 1 | S0 S1 S2 | 54 | 170 | 8 | 173 | 13.5 / 16.9 / 17.6 | 1559 | 0 | 0 |
| 2 | S3 S4 | 65 | 228 | 9 | 229 | 20.9 / 22.1 / 17.9 | 1826 | 1 | 0 |
| 3 | S5 S6 | 208 | 882 | 11 | 885 | 81.7 / 22.2 / 17.7 | 4773 | 0 | 0 |

**OK**
