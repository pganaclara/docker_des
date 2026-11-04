# 20261104-125921-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 972 candidates, 11 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **128.2 ms** (sd 13.8, 118.2 .. 204.6); candidates 34.2 | re-randomizing 57.3 | sums 3.7 | parts and zero tests 16.7 (testing 12.4)
- emulation: none (this machine)
- between events, this machine: 0.94 s; ESP32-S3 estimate: 240.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 419 | — | — | 419 Enc(0) | — | 1942 | 0 | 0 |
| 1 | Monolithic | 419 | 972 | 11 | 983 | 64.2 / 1.5 / 11.6 | 4988 | 0 | 0 |

**OK**
