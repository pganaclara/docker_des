# 20261104-125826-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 74 candidates, 7 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 29 signed records checked
- step: **23.9 ms** (sd 1.8, 22.0 .. 30.1); candidates 2.9 | re-randomizing 6.4 | sums 1.7 | parts and zero tests 11.2 (testing 8.1)
- emulation: none (this machine)
- between events, this machine: 0.08 s; ESP32-S3 estimate: 19.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 45 | — | — | 45 Enc(0) | — | 202 | 0 | 0 |
| 1 | Monolithic | 45 | 74 | 7 | 81 | 4.3 / 1.0 / 7.5 | 515 | 0 | 0 |

**OK**
