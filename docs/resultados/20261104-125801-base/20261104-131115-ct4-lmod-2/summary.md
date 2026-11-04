# 20261104-131115-ct4-lmod-2

- problem `supervisor_data_cluster_tool_4.h`, family **LMOD**, 2 factor(s), 1671 states, 6860 candidates, 15 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 60 steps; decisions **PASS** (61 checked); 122 signed records checked
- step: **858.7 ms** (sd 74.4, 815.6 .. 1287.9); candidates 239.1 | re-randomizing 238.5 | sums 293.2 | parts and zero tests 23.6 (testing 18.5)
- emulation: none (this machine)
- between events, this machine: 6.71 s; ESP32-S3 estimate: 1676.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 1671 | — | — | 1671 Enc(0) | — | 10333 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 1.9 / 7.0 / 16.2 | 2026 | 0 | 0 |
| 2 | S1 | 1661 | 6834 | 14 | 6845 | 580.9 / 8.3 / 16.0 | 42201 | 0 | 0 |

**OK**
