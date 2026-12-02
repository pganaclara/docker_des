# 20261202-122229-emu-ct3-loc-3-all

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **1384.5 ms** (sd 1.4, 1383.3 .. 1388.3); first row at 131.4; zero tests 1252.7; per event, records included, 1388.2 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.23 s here; ESP32-S3 estimate 85.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 8 | 4.96 / 516.9 | 360 / 0 / 0 | 274 | 0 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 7 | 6.57 / 518.2 | 315 / 0 / 0 | 273 | 0 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 3 | 0.01 / 387.0 | 135 / 0 / 0 | 228 | 0 | 0 |

**OK**
