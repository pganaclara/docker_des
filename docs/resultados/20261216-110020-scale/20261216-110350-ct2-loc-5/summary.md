# 20261216-110350-ct2-loc-5

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **9.9 ms** (sd 9.7, 5.5 .. 47.1); first row at 1.8; zero tests 16.9; per event, records included, 10.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.14 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 160 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.3 | 58 / 0 / 0 | 118 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 29 / 0 / 0 | 89 | 0 | 0 |
| 3 | LR12 | 3 | 2 | 1 | 3 | 0.03 / 1.8 | 87 / 0 / 0 | 119 | 0 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.7 | 58 / 0 / 0 | 117 | 0 | 0 |
| 5 | LC24 | 4 | 1 | 1 | 2 | 0.02 / 1.0 | 58 / 0 / 0 | 91 | 0 | 0 |

**OK**
