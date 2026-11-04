# 20261104-161626-plan-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- planner: 500 steps; decisions **PASS** (501 checked); 1002 signed records checked
- step: **100.7 ms** (sd 7.3, 93.3 .. 151.7); candidates 21.4 | re-randomizing 25.8 | sums 30.4 | parts and zero tests 17.8 (testing 13.8)
- emulation: none (this machine)
- between events, this machine: 0.58 s; ESP32-S3 estimate: 141.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 11011 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 1.9 / 7.0 / 12.0 | 8518 | 0 | 0 |
| 2 | S1 | 167 | 572 | 10 | 579 | 51.0 / 7.8 / 12.0 | 36016 | 0 | 0 |

**OK**
