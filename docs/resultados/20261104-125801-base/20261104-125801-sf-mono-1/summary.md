# 20261104-125801-sf-mono-1

- problem `supervisor_data_small_factory.h`, family **MONO**, 1 factor(s), 6 states, 8 candidates, 2 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 4 steps; decisions **PASS** (5 checked); 5 signed records checked
- step: **6.7 ms** (sd 0.4, 6.3 .. 7.1); candidates 0.5 | re-randomizing 0.9 | sums 0.5 | parts and zero tests 4.5 (testing 2.7)
- emulation: none (this machine)
- between events, this machine: 0.01 s; ESP32-S3 estimate: 2.4 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 6 | — | — | 6 Enc(0) | — | 18 | 0 | 0 |
| 1 | Monolithic | 6 | 8 | 2 | 10 | 0.2 / 0.3 / 2.4 | 30 | 0 | 0 |

**OK**
