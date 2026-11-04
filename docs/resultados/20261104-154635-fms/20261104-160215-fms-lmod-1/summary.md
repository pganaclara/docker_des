# 20261104-160215-fms-lmod-1

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **189.7 ms** (sd 6.0, 184.0 .. 224.0); candidates 44.3 | re-randomizing 41.9 | sums 69.8 | parts and zero tests 21.3 (testing 16.3)
- emulation: none (this machine)
- between events, this machine: 1.16 s; ESP32-S3 estimate: 315.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 1546 | 0 | 0 |
| 1 | S0 S1 S2 S3 S4 S5 S6 | 327 | 1280 | 15 | 1287 | 95.2 / 26.9 / 14.8 | 6488 | 0 | 0 |

**OK**
