# 20261104-153216-emu-ct4-lmod-2

- problem `supervisor_data_cluster_tool_4.h`, family **LMOD**, 2 factor(s), 1671 states, 6860 candidates, 15 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- planner: 10 steps; decisions **PASS** (11 checked); 22 signed records checked
- step: **79203.9 ms** (sd 89.0, 79151.6 .. 79451.0); candidates 784.8 | re-randomizing 29983.4 | sums 46158.0 | parts and zero tests 2248.9 (testing 2132.3)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 5.90 s; ESP32-S3 estimate: 1676.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 1671 | — | — | 1671 Enc(0) | — | 2206 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 212.5 / 687.9 / 1558.7 | 1092 | 1 | 0 |
| 2 | S1 | 1661 | 6834 | 14 | 6845 | 68227.0 / 849.9 / 1558.1 | 7057 | 6 | 0 |

**OK**
