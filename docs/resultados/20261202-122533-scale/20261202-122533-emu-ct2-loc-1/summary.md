# 20261202-122533-emu-ct2-loc-1

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 29 signed records checked
- step: **1036.9 ms** (sd 1.3, 1035.5 .. 1040.3); first row at 131.1; zero tests 797.5; per event, records included, 1038.2 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.14 s here; ESP32-S3 estimate 49.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 33 | 0 | 0 |
| 1 | L11 L13 L15 L17 L21 L25 L27 | 15 | 7 | 0 | 7 | 0.02 / 892.4 | 203 / 0 / 0 | 263 | 0 | 0 |

**OK**
