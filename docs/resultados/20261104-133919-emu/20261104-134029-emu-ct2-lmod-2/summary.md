# 20261104-134029-emu-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 76 candidates, 7 rows (3 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 58 signed records checked
- step: **2811.9 ms** (sd 19.9, 2804.4 .. 2912.9); candidates 21.0 | re-randomizing 509.0 | sums 1185.6 | parts and zero tests 1109.8 (testing 993.6)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.06 s; ESP32-S3 estimate: 12.9 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 28 | — | — | 28 Enc(0) | — | 236 | 0 | 0 |
| 1 | S0 | 10 | 26 | 4 | 27 | 227.9 / 730.1 / 772.5 | 377 | 0 | 0 |
| 2 | S1 | 18 | 50 | 6 | 53 | 475.7 / 764.1 / 771.5 | 433 | 0 | 0 |

**OK**
