# 20261216-151342-ct2-loc-1

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 29 signed records checked
- step: **8.4 ms** (sd 1.4, 6.9 .. 10.9); first row at 0.5; zero tests 7.7; per event, records included, 8.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.38 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 33 | 0 | 0 |
| 1 | LR10 LC11 LR12 LR23 LC24 | 23 | 9 | 0 | 9 | 0.01 / 5.1 | 261 / 0 / 0 | 320 | 0 | 0 |

**OK**
