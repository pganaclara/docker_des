# 20261202-104137-loss5-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **375.7 ms** (sd 750.0, 6.1 .. 2332.5); first row at 1.3; zero tests 5.9; per event, records included, 520.6 ms
- emulation: none (this machine); 5 % of the frames dropped
- boot of the supervisor nodes (initial state and stock): 0.07 s here; ESP32-S3 estimate 28.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 76 | 5 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 4 | 0.01 / 5.1 | 116 / 0 / 0 | 205 | 3 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 3 | 0.01 / 3.8 | 87 / 0 / 0 | 177 | 4 | 0 |

**OK**
