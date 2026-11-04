# 20261104-125838-ct2-lmod-1

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 29 signed records checked
- step: **29.7 ms** (sd 2.1, 27.7 .. 35.2); candidates 2.9 | re-randomizing 3.9 | sums 10.4 | parts and zero tests 11.3 (testing 8.1)
- emulation: none (this machine)
- between events, this machine: 0.08 s; ESP32-S3 estimate: 19.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 146 | 0 | 0 |
| 1 | S0 S1 | 28 | 76 | 7 | 80 | 5.6 / 8.1 / 7.5 | 515 | 0 | 0 |

**OK**
