# 20261216-151606-ct2-loc-5

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **10.7 ms** (sd 11.0, 5.7 .. 48.9); first row at 1.7; zero tests 22.8; per event, records included, 11.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.16 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 161 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.2 | 58 / 0 / 0 | 122 | 2 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.5 | 29 / 0 / 0 | 92 | 1 | 0 |
| 3 | LR12 | 4 | 3 | 0 | 3 | 0.01 / 2.6 | 87 / 0 / 0 | 153 | 3 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.6 | 58 / 0 / 0 | 119 | 0 | 0 |
| 5 | LC24 | 8 | 1 | 0 | 1 | 0.01 / 0.9 | 29 / 0 / 0 | 94 | 1 | 0 |

**OK**
