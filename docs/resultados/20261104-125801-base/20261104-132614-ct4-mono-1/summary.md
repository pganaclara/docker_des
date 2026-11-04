# 20261104-132614-ct4-mono-1

- problem `supervisor_data_cluster_tool_4.h`, family **MONO**, 1 factor(s), 4184 states, 12630 candidates, 15 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 60 steps; decisions **PASS** (61 checked); 61 signed records checked
- step: **1273.0 ms** (sd 90.9, 1188.0 .. 1763.7); candidates 422.0 | re-randomizing 551.4 | sums 128.9 | parts and zero tests 22.2 (testing 16.6)
- emulation: none (this machine)
- between events, this machine: 11.56 s; ESP32-S3 estimate: 3096.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 4184 | — | — | 4184 Enc(0) | — | 25298 | 0 | 0 |
| 1 | Monolithic | 4184 | 12630 | 15 | 12645 | 814.3 / 2.1 / 15.3 | 76941 | 0 | 0 |

**OK**
