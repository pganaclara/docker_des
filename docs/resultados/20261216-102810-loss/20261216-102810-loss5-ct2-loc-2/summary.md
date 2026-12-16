# 20261216-102810-loss5-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **389.7 ms** (sd 690.0, 4.9 .. 3149.8); first row at 0.7; zero tests 8.3; per event, records included, 525.3 ms
- frames dropped: 5 %
- boot of the supervisor nodes (initial state and stock): 0.29 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 87 | 5 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.03 / 2.7 | 174 / 0 / 0 | 238 | 11 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.03 / 1.6 | 116 / 0 / 0 | 179 | 8 | 0 |

**OK**
