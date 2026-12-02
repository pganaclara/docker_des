# 20261202-112728-emu-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 10 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **1270.9 ms** (sd 1.8, 1270.0 .. 1279.3); first row at 131.2; zero tests 1139.4; per event, records included, 1273.5 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.12 s here; ESP32-S3 estimate 43.6 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 10 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 513.4 | 116 / 0 / 0 | 177 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 772.2 | 174 / 0 / 0 | 235 | 0 | 0 |

**OK**
