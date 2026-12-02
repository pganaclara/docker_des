# 20261202-111755-emu-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **1513.8 ms** (sd 1.3, 1511.6 .. 1519.0); first row at 240.6; zero tests 1252.8; per event, records included, 1517.4 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.97 s here; ESP32-S3 estimate 311.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 24 | 356.17 / 516.8 | 1080 / 0 / 0 | 279 | 4 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 30 | 463.19 / 518.3 | 1350 / 0 / 0 | 274 | 0 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 9 | 107.15 / 387.0 | 405 / 0 / 0 | 319 | 3 | 0 |

**OK**
