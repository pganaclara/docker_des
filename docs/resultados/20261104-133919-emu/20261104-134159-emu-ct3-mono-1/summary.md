# 20261104-134159-emu-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 972 candidates, 11 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **10929.4 ms** (sd 167.3, 10548.2 .. 11186.8); candidates 112.0 | re-randomizing 7792.6 | sums 1376.1 | parts and zero tests 1573.3 (testing 1457.5)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.78 s; ESP32-S3 estimate: 240.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 419 | — | — | 419 Enc(0) | — | 2030 | 0 | 0 |
| 1 | Monolithic | 419 | 972 | 11 | 983 | 8516.1 / 193.1 / 1227.3 | 4988 | 0 | 0 |

**OK**
