# 20261202-111323-emu-ct2-loc-2-priv

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **1037.2 ms** (sd 0.4, 1036.5 .. 1037.9); first row at 239.7; zero tests 797.3; per event, records included, 1039.9 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.22 s here; ESP32-S3 estimate 87.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 13 | 161.36 / 510.2 | 377 / 0 / 0 | 177 | 0 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 9 | 107.31 / 382.5 | 261 / 0 / 0 | 148 | 0 | 0 |

**OK**
