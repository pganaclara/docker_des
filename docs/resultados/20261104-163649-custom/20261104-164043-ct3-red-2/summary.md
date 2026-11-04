# 20261104-164043-ct3-red-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD_RED**, 2 factor(s), 78 states, 372 candidates, 11 rows (2 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **67.2 ms** (sd 6.3, 62.4 .. 88.8); candidates 13.5 | re-randomizing 11.5 | sums 21.4 | parts and zero tests 18.0 (testing 13.9)
- emulation: none (this machine)
- between events, this machine: 0.36 s; ESP32-S3 estimate: 89.2 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 78 | — | — | 78 Enc(0) | — | 585 | 0 | 0 |
| 1 | S0_red | 3 | 15 | 3 | 16 | 0.3 / 4.8 / 12.2 | 722 | 1 | 0 |
| 2 | S1_red | 75 | 357 | 10 | 365 | 27.8 / 5.7 / 12.1 | 2218 | 1 | 0 |

**OK**
