# 20261104-163658-esf-lmod-2

- problem `supervisor_data_extended_small_factory.h`, family **LMOD**, 2 factor(s), 12 states, 28 candidates, 3 rows (1 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 6 steps; decisions **PASS** (7 checked); 14 signed records checked
- step: **10.7 ms** (sd 0.2, 10.5 .. 11.0); candidates 1.0 | re-randomizing 1.4 | sums 2.8 | parts and zero tests 5.0 (testing 3.1)
- emulation: none (this machine)
- between events, this machine: 0.01 s; ESP32-S3 estimate: 3.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 12 | — | — | 12 Enc(0) | — | 49 | 0 | 0 |
| 1 | S0 | 6 | 14 | 2 | 15 | 0.7 / 2.0 / 2.6 | 58 | 1 | 0 |
| 2 | S1 | 6 | 14 | 2 | 15 | 0.7 / 2.0 / 2.6 | 58 | 1 | 0 |

**OK**
