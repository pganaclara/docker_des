# 20261104-135031-emu-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 598 candidates, 11 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **9392.2 ms** (sd 24.8, 9362.3 .. 9539.4); candidates 75.5 | re-randomizing 3208.4 | sums 4476.6 | parts and zero tests 1678.4 (testing 1562.1)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.47 s; ESP32-S3 estimate: 141.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 177 | — | — | 177 Enc(0) | — | 1199 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 230.4 / 743.0 / 1228.2 | 1029 | 0 | 0 |
| 2 | S1 | 167 | 572 | 10 | 579 | 6288.7 / 843.7 / 1227.5 | 3184 | 0 | 0 |

**OK**
