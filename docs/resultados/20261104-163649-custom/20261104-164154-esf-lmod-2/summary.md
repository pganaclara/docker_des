# 20261104-164154-esf-lmod-2

- problem `supervisor_data_extended_small_factory.h`, family **LMOD**, 2 factor(s), 12 states, 28 candidates, 3 rows (1 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 6 steps; decisions **PASS** (7 checked); 14 signed records checked
- step: **18.7 ms** (sd 3.0, 15.6 .. 23.2); candidates 1.1 | re-randomizing 2.7 | sums 5.6 | parts and zero tests 8.7 (testing 5.9)
- emulation: none (this machine)
- between events, this machine: 0.03 s; ESP32-S3 estimate: 3.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 12 | — | — | 12 Enc(0) | — | 47 | 0 | 0 |
| 1 | S0 | 6 | 14 | 2 | 15 | 1.4 / 3.7 / 5.2 | 56 | 0 | 0 |
| 2 | S1 | 6 | 14 | 2 | 15 | 1.5 / 4.4 / 4.9 | 56 | 0 | 0 |

**OK**
