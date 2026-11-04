# 20261104-163934-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **99.3 ms** (sd 6.9, 93.6 .. 138.5); candidates 21.4 | re-randomizing 25.6 | sums 29.3 | parts and zero tests 17.7 (testing 13.7)
- emulation: none (this machine)
- between events, this machine: 0.56 s; ESP32-S3 estimate: 141.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 979 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 1.8 / 6.9 / 11.9 | 764 | 0 | 0 |
| 2 | S1 | 167 | 572 | 10 | 579 | 50.0 / 7.7 / 11.9 | 3184 | 0 | 0 |

**OK**
