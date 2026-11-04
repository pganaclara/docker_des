# 20261104-164328-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 972 candidates, 11 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **123.1 ms** (sd 2.6, 118.2 .. 130.9); candidates 34.1 | re-randomizing 53.8 | sums 3.4 | parts and zero tests 15.8 (testing 11.6)
- emulation: none (this machine)
- between events, this machine: 0.90 s; ESP32-S3 estimate: 240.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 419 | — | — | 419 Enc(0) | — | 1942 | 0 | 0 |
| 1 | Monolithic | 419 | 972 | 11 | 983 | 60.7 / 1.5 / 10.9 | 4988 | 0 | 0 |

**OK**
