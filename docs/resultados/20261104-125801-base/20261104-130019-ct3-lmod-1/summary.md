# 20261104-130019-ct3-lmod-1

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **101.4 ms** (sd 14.5, 92.5 .. 170.7); candidates 21.7 | re-randomizing 24.9 | sums 30.6 | parts and zero tests 17.2 (testing 12.8)
- emulation: none (this machine)
- between events, this machine: 0.58 s; ESP32-S3 estimate: 148.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 886 | 0 | 0 |
| 1 | S0 S1 | 177 | 598 | 11 | 606 | 51.3 / 8.7 / 11.8 | 3316 | 0 | 0 |

**OK**
