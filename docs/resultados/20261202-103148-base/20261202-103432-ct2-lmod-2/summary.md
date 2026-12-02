# 20261202-103432-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 10 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **10.8 ms** (sd 1.7, 8.0 .. 15.4); first row at 1.2; zero tests 8.7; per event, records included, 13.1 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.11 s here; ESP32-S3 estimate 43.6 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 10 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 5.8 | 116 / 0 / 0 | 176 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 8.2 | 174 / 0 / 0 | 234 | 0 | 0 |

**OK**
