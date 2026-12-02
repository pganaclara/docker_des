# 20261202-121305-emu-ct2-loc-2-all

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; no option
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **928.9 ms** (sd 0.5, 928.2 .. 930.0); first row at 131.2; zero tests 797.4; per event, records included, 931.4 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.09 s here; ESP32-S3 estimate 28.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 4 | 0.02 / 510.1 | 116 / 0 / 0 | 177 | 0 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 3 | 0.01 / 382.4 | 87 / 0 / 0 | 148 | 0 | 0 |

**OK**
