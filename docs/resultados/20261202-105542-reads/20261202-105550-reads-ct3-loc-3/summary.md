# 20261202-105550-reads-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **10.7 ms** (sd 1.7, 7.3 .. 13.7); first row at 1.2; zero tests 9.3; per event, records included, 14.0 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.26 s here; ESP32-S3 estimate 85.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 147 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 8 | 0.05 / 4.8 | 360 / 0 / 0 | 278 | 4 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 7 | 0.06 / 5.0 | 315 / 0 / 0 | 272 | 0 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 3 | 0.01 / 3.6 | 135 / 0 / 0 | 232 | 3 | 0 |

**OK**
