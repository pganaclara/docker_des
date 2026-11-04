# 20261104-161100-loss10-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **1841.5 ms** (sd 1061.6, 23.9 .. 4027.5); candidates 331.0 | re-randomizing 3.5 | sums 289.0 | parts and zero tests 1218.4 (testing 7.3)
- emulation: none (this machine); 10 % of the frames dropped
- between events, this machine: 0.04 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 292 | 18 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 1.6 / 5.8 / 6.4 | 486 | 26 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 3.3 / 6.2 / 6.3 | 520 | 40 | 0 |

**OK**
