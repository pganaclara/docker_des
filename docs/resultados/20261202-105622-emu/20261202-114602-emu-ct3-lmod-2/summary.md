# 20261202-114602-emu-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 14 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 90 signed records checked
- step: **1726.2 ms** (sd 0.8, 1725.4 .. 1730.1); first row at 131.1; zero tests 1594.7; per event, records included, 1728.7 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.43 s here; ESP32-S3 estimate 140.2 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 14 tested | — | 0 | — | — | 97 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 519.4 | 180 / 0 / 0 | 359 | 0 | 0 |
| 2 | S1 | 167 | 10 | 0 | 10 | 0.01 / 1433.1 | 450 / 0 / 0 | 543 | 0 | 0 |

**OK**
