# 20261104-125852-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **51.5 ms** (sd 13.9, 34.5 .. 96.3); candidates 2.7 | re-randomizing 7.6 | sums 18.1 | parts and zero tests 22.5 (testing 16.7)
- emulation: none (this machine)
- between events, this machine: 0.10 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 207 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 3.3 / 13.2 / 14.7 | 376 | 0 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 7.4 / 13.1 / 14.9 | 432 | 0 | 0 |

**OK**
