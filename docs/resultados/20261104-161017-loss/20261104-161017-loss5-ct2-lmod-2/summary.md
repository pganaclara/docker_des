# 20261104-161017-loss5-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **948.8 ms** (sd 744.1, 23.2 .. 2327.1); candidates 230.9 | re-randomizing 3.4 | sums 168.1 | parts and zero tests 546.5 (testing 7.3)
- emulation: none (this machine); 5 % of the frames dropped
- between events, this machine: 0.04 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 253 | 10 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 1.6 / 5.9 / 6.3 | 435 | 18 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 3.2 / 6.0 / 6.3 | 470 | 22 | 0 |

**OK**
