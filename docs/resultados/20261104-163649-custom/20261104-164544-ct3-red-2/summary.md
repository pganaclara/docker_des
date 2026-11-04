# 20261104-164544-ct3-red-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD_RED**, 2 factor(s), 78 states, 372 candidates, 11 rows (2 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **64.8 ms** (sd 1.2, 62.8 .. 69.4); candidates 13.4 | re-randomizing 10.9 | sums 20.4 | parts and zero tests 17.4 (testing 13.2)
- emulation: none (this machine)
- between events, this machine: 0.35 s; ESP32-S3 estimate: 89.2 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 78 | — | — | 78 Enc(0) | — | 583 | 0 | 0 |
| 1 | S0_red | 3 | 15 | 3 | 16 | 0.3 / 4.6 / 11.6 | 720 | 0 | 0 |
| 2 | S1_red | 75 | 357 | 10 | 365 | 26.3 / 5.5 / 11.8 | 2216 | 0 | 0 |

**OK**
