# 20261216-110200-ct2-loc-1

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 29 signed records checked
- step: **9.7 ms** (sd 0.4, 9.3 .. 11.5); first row at 0.5; zero tests 9.0; per event, records included, 9.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.42 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 33 | 0 | 0 |
| 1 | LR10 LC11 LR12 LR23 LC24 | 18 | 8 | 1 | 9 | 0.04 / 4.2 | 261 / 0 / 0 | 291 | 0 | 0 |

**OK**
