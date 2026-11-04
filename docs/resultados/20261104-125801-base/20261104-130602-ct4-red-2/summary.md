# 20261104-130602-ct4-red-2

- problem `supervisor_data_cluster_tool_4.h`, family **LMOD_RED**, 2 factor(s), 805 states, 4241 candidates, 15 rows (2 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 60 steps; decisions **PASS** (61 checked); 122 signed records checked
- step: **561.6 ms** (sd 93.5, 488.9 .. 880.8); candidates 149.6 | re-randomizing 124.0 | sums 229.7 | parts and zero tests 26.9 (testing 21.3)
- emulation: none (this machine)
- between events, this machine: 4.41 s; ESP32-S3 estimate: 1037.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 805 | — | — | 805 Enc(0) | — | 5174 | 0 | 0 |
| 1 | S0_red | 3 | 15 | 3 | 16 | 0.3 / 5.0 / 18.8 | 1682 | 1 | 0 |
| 2 | S1_red | 802 | 4226 | 14 | 4238 | 377.6 / 6.9 / 19.0 | 26541 | 0 | 0 |

**OK**
