# 20261104-131903-ct4-lmod-1

- problem `supervisor_data_cluster_tool_4.h`, family **LMOD**, 2 factor(s), 1671 states, 6860 candidates, 15 rows (3 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 60 steps; decisions **PASS** (61 checked); 61 signed records checked
- step: **811.7 ms** (sd 78.0, 761.4 .. 1281.8); candidates 231.1 | re-randomizing 214.4 | sums 284.2 | parts and zero tests 21.4 (testing 16.1)
- emulation: none (this machine)
- between events, this machine: 6.18 s; ESP32-S3 estimate: 1682.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 1671 | — | — | 1671 Enc(0) | — | 10208 | 0 | 0 |
| 1 | S0 S1 | 1671 | 6860 | 15 | 6872 | 545.3 / 8.6 / 14.7 | 42321 | 0 | 0 |

**OK**
