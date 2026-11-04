# 20261104-130142-ct3-red-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD_RED**, 2 factor(s), 78 states, 372 candidates, 11 rows (2 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **73.5 ms** (sd 12.4, 63.0 .. 105.9); candidates 13.5 | re-randomizing 12.6 | sums 23.2 | parts and zero tests 21.5 (testing 16.1)
- emulation: none (this machine)
- between events, this machine: 0.41 s; ESP32-S3 estimate: 89.2 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 78 | — | — | 78 Enc(0) | — | 583 | 0 | 0 |
| 1 | S0_red | 3 | 15 | 3 | 16 | 0.4 / 5.1 / 15.1 | 720 | 0 | 0 |
| 2 | S1_red | 75 | 357 | 10 | 365 | 30.5 / 6.5 / 15.4 | 2216 | 0 | 0 |

**OK**
