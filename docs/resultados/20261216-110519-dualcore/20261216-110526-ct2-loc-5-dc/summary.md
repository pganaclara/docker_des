# 20261216-110526-ct2-loc-5-dc

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **7.6 ms** (sd 0.8, 6.0 .. 9.2); first row at 1.8; zero tests 19.4; per event, records included, 8.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.19 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 163 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.2 | 58 / 0 / 0 | 117 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.7 | 29 / 0 / 0 | 93 | 1 | 0 |
| 3 | LR12 | 3 | 2 | 1 | 3 | 0.03 / 1.6 | 87 / 0 / 0 | 122 | 2 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.8 | 58 / 0 / 0 | 122 | 2 | 0 |
| 5 | LC24 | 4 | 1 | 1 | 2 | 0.02 / 1.0 | 58 / 0 / 0 | 94 | 1 | 0 |

**OK**
