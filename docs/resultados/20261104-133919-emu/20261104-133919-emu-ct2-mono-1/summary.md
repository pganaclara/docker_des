# 20261104-133919-emu-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 74 candidates, 7 rows (0 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 28 steps; decisions **PASS** (29 checked); 29 signed records checked
- step: **2133.9 ms** (sd 37.0, 2082.4 .. 2216.1); candidates 8.5 | re-randomizing 822.4 | sums 252.0 | parts and zero tests 1043.0 (testing 927.5)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.08 s; ESP32-S3 estimate: 19.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 45 | — | — | 45 Enc(0) | — | 202 | 0 | 0 |
| 1 | Monolithic | 45 | 74 | 7 | 81 | 537.5 / 121.2 / 771.2 | 516 | 0 | 0 |

**OK**
