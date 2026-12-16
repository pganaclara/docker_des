# 20261216-152037-ct2-loc-5-dc

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **5.8 ms** (sd 0.6, 5.0 .. 7.3); first row at 1.6; zero tests 15.4; per event, records included, 6.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.14 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 161 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.0 | 58 / 0 / 0 | 122 | 2 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 29 / 0 / 0 | 88 | 0 | 0 |
| 3 | LR12 | 4 | 3 | 0 | 3 | 0.01 / 2.3 | 87 / 0 / 0 | 147 | 0 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.5 | 58 / 0 / 0 | 117 | 0 | 0 |
| 5 | LC24 | 8 | 1 | 0 | 1 | 0.01 / 1.1 | 29 / 0 / 0 | 92 | 1 | 0 |

**OK**
