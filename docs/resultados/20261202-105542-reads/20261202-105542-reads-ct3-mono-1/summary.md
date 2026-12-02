# 20261202-105542-reads-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **66.7 ms** (sd 8.5, 51.2 .. 81.1); first row at 8.7; zero tests 10.6; per event, records included, 68.3 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.55 s here; ESP32-S3 estimate 207.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.02 / 65.5 | 495 / 0 / 0 | 586 | 0 | 0 |

**OK**
