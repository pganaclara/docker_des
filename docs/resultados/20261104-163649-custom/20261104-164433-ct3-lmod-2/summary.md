# 20261104-164433-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **101.1 ms** (sd 6.8, 96.5 .. 127.5); candidates 21.6 | re-randomizing 26.1 | sums 30.1 | parts and zero tests 17.9 (testing 13.9)
- emulation: none (this machine)
- between events, this machine: 0.58 s; ESP32-S3 estimate: 141.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 979 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 1.9 / 7.1 / 12.1 | 764 | 0 | 0 |
| 2 | S1 | 167 | 572 | 10 | 579 | 50.9 / 7.9 / 12.0 | 3184 | 0 | 0 |

**OK**
