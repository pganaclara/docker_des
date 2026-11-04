# 20261104-125908-ct2-red-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD_RED**, 2 factor(s), 9 states, 43 candidates, 7 rows (1 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **19.7 ms** (sd 1.0, 18.1 .. 22.2); candidates 1.6 | re-randomizing 1.5 | sums 4.1 | parts and zero tests 12.5 (testing 9.5)
- emulation: none (this machine)
- between events, this machine: 0.03 s; ESP32-S3 estimate: 7.8 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 9 | — | — | 9 Enc(0) | — | 179 | 0 | 0 |
| 1 | S0_red | 3 | 15 | 3 | 17 | 0.3 / 2.8 / 8.4 | 348 | 0 | 0 |
| 2 | S1_red | 6 | 28 | 5 | 32 | 0.8 / 3.2 / 8.4 | 376 | 0 | 0 |

**OK**
