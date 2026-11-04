# 20261104-155635-fms-lmod-3

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 3 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 135 signed records checked
- step: **167.0 ms** (sd 15.0, 159.5 .. 257.9); candidates 34.0 | re-randomizing 50.5 | sums 65.4 | parts and zero tests 25.9 (testing 21.9)
- emulation: none (this machine)
- between events, this machine: 0.98 s; ESP32-S3 estimate: 216.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1775 | 0 | 0 |
| 1 | S0 S1 S2 | 54 | 170 | 8 | 173 | 13.4 / 15.7 / 17.4 | 1562 | 0 | 0 |
| 2 | S3 S4 | 65 | 228 | 9 | 229 | 19.7 / 22.9 / 17.6 | 1824 | 0 | 0 |
| 3 | S5 S6 | 208 | 882 | 11 | 885 | 81.1 / 22.0 / 17.6 | 4774 | 0 | 0 |

**OK**
