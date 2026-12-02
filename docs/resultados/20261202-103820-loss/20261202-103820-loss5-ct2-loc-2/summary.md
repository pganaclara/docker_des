# 20261202-103820-loss5-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **120.1 ms** (sd 281.6, 6.2 .. 1335.8); first row at 1.2; zero tests 6.6; per event, records included, 457.1 ms
- emulation: none (this machine); 5 % of the frames dropped
- boot of the supervisor nodes (initial state and stock): 0.10 s here; ESP32-S3 estimate 28.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 77 | 1 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 4 | 0.01 / 5.0 | 116 / 0 / 0 | 202 | 6 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 3 | 0.01 / 3.9 | 87 / 0 / 0 | 175 | 4 | 0 |

**OK**
