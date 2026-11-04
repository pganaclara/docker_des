# 20261104-161444-plan-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- planner: 1000 steps; decisions **PASS** (1001 checked); 2002 signed records checked
- step: **31.5 ms** (sd 7.2, 26.3 .. 117.8); candidates 2.1 | re-randomizing 4.5 | sums 11.5 | parts and zero tests 13.1 (testing 9.9)
- emulation: none (this machine)
- between events, this machine: 0.06 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 7011 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 2.1 / 8.0 / 8.5 | 13012 | 0 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 4.4 / 8.2 / 8.6 | 15012 | 0 | 0 |

**OK**
