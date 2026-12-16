# 20261216-151152-ct2-loc-5

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **9.9 ms** (sd 10.4, 5.8 .. 50.6); first row at 1.8; zero tests 18.5; per event, records included, 11.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.13 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 160 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.1 | 58 / 0 / 0 | 120 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 29 / 0 / 0 | 89 | 0 | 0 |
| 3 | LR12 | 4 | 3 | 0 | 3 | 0.01 / 2.5 | 87 / 0 / 0 | 148 | 0 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.7 | 58 / 0 / 0 | 117 | 0 | 0 |
| 5 | LC24 | 8 | 1 | 0 | 1 | 0.01 / 1.0 | 29 / 0 / 0 | 89 | 0 | 0 |

**OK**
