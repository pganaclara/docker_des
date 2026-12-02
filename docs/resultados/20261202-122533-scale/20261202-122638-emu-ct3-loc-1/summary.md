# 20261202-122638-emu-ct3-loc-1

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **1580.0 ms** (sd 16.7, 1566.3 .. 1621.0); first row at 142.8; zero tests 1253.5; per event, records included, 1581.3 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.50 s here; ESP32-S3 estimate 163.6 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | L11 L13 L15 L17 L21 L23 L25 L27 L31 L35 L37 | 45 | 11 | 4 | 15 | 11.59 / 1423.3 | 675 / 0 / 0 | 587 | 0 | 0 |

**OK**
