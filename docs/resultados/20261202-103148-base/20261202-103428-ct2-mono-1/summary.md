# 20261202-103428-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 7 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 29 signed records checked
- step: **12.3 ms** (sd 1.4, 10.4 .. 14.7); first row at 1.9; zero tests 6.3; per event, records included, 13.6 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.18 s here; ESP32-S3 estimate 56.3 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 33 | 0 | 0 |
| 1 | Monolithic | 45 | 7 | 0 | 7 | 0.01 / 11.6 | 203 / 0 / 0 | 262 | 0 | 0 |

**OK**
