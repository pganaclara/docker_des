# 20261216-110358-ct3-loc-1

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **15.7 ms** (sd 1.8, 12.9 .. 20.2); first row at 1.0; zero tests 12.5; per event, records included, 15.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.68 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | LR10 LC11 LR12 LR23 LC24 LR35 LC36 | 158 | 13 | 12 | 25 | 0.50 / 13.6 | 1125 / 0 / 0 | 676 | 0 | 0 |

**OK**
