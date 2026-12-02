# 20261202-105142-plan-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 1001 signed records checked
- step: **62.3 ms** (sd 7.1, 48.1 .. 114.2); first row at 8.3; zero tests 9.5; per event, records included, 68.7 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.60 s here; ESP32-S3 estimate 147.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 1005 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.02 / 61.4 | 231 / 10780 / 0 | 13014 | 0 | 0 |

**OK**
