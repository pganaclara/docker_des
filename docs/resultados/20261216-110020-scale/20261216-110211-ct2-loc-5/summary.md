# 20261216-110211-ct2-loc-5

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **8.1 ms** (sd 8.7, 4.6 .. 39.4); first row at 1.6; zero tests 15.1; per event, records included, 8.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.15 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 163 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.0 | 58 / 0 / 0 | 117 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.5 | 29 / 0 / 0 | 93 | 1 | 0 |
| 3 | LR12 | 3 | 2 | 1 | 3 | 0.02 / 1.7 | 87 / 0 / 0 | 122 | 2 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.3 | 58 / 0 / 0 | 122 | 2 | 0 |
| 5 | LC24 | 4 | 1 | 1 | 2 | 0.03 / 1.1 | 58 / 0 / 0 | 94 | 1 | 0 |

**OK**
