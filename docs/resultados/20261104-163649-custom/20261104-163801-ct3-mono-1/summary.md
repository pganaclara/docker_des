# 20261104-163801-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 972 candidates, 11 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **122.4 ms** (sd 2.2, 117.8 .. 127.4); candidates 33.9 | re-randomizing 53.5 | sums 3.3 | parts and zero tests 15.8 (testing 11.6)
- emulation: none (this machine)
- between events, this machine: 0.90 s; ESP32-S3 estimate: 240.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 419 | — | — | 419 Enc(0) | — | 1942 | 0 | 0 |
| 1 | Monolithic | 419 | 972 | 11 | 983 | 60.3 / 1.4 / 10.9 | 4988 | 0 | 0 |

**OK**
