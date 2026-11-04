# 20261104-163710-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 74 candidates, 7 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 29 signed records checked
- step: **20.3 ms** (sd 0.5, 19.5 .. 21.2); candidates 2.7 | re-randomizing 5.1 | sums 1.4 | parts and zero tests 9.3 (testing 6.6)
- emulation: none (this machine)
- between events, this machine: 0.07 s; ESP32-S3 estimate: 19.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 45 | — | — | 45 Enc(0) | — | 202 | 0 | 0 |
| 1 | Monolithic | 45 | 74 | 7 | 81 | 3.4 / 0.8 / 6.0 | 515 | 0 | 0 |

**OK**
