# 20261104-163856-ct3-lmod-1

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **94.9 ms** (sd 2.0, 90.7 .. 101.6); candidates 20.9 | re-randomizing 23.0 | sums 28.1 | parts and zero tests 16.1 (testing 11.7)
- emulation: none (this machine)
- between events, this machine: 0.54 s; ESP32-S3 estimate: 148.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 886 | 0 | 0 |
| 1 | S0 S1 | 177 | 598 | 11 | 606 | 47.6 / 8.1 / 10.9 | 3316 | 0 | 0 |

**OK**
