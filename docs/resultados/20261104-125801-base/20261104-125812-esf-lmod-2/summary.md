# 20261104-125812-esf-lmod-2

- problem `supervisor_data_extended_small_factory.h`, family **LMOD**, 2 factor(s), 12 states, 28 candidates, 3 rows (1 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 6 steps; decisions **PASS** (7 checked); 14 signed records checked
- step: **13.0 ms** (sd 0.8, 12.3 .. 14.5); candidates 1.1 | re-randomizing 1.8 | sums 3.5 | parts and zero tests 6.2 (testing 3.8)
- emulation: none (this machine)
- between events, this machine: 0.02 s; ESP32-S3 estimate: 3.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 12 | — | — | 12 Enc(0) | — | 49 | 0 | 0 |
| 1 | S0 | 6 | 14 | 2 | 15 | 1.0 / 2.6 / 3.3 | 58 | 1 | 0 |
| 2 | S1 | 6 | 14 | 2 | 15 | 0.9 / 2.5 / 3.5 | 58 | 1 | 0 |

**OK**
