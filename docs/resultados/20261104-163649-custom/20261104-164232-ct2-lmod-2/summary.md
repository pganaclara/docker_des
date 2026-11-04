# 20261104-164232-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **29.5 ms** (sd 1.0, 27.9 .. 33.3); candidates 2.1 | re-randomizing 4.3 | sums 10.7 | parts and zero tests 12.2 (testing 9.3)
- emulation: none (this machine)
- between events, this machine: 0.06 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 207 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 2.0 / 7.5 / 8.0 | 376 | 0 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 4.1 / 7.8 / 8.0 | 432 | 0 | 0 |

**OK**
