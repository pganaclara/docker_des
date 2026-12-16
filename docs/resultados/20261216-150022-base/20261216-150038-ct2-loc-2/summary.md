# 20261216-150038-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **9.5 ms** (sd 7.6, 5.7 .. 38.7); first row at 0.7; zero tests 12.1; per event, records included, 9.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.31 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 67 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 3.5 | 174 / 0 / 0 | 242 | 6 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 1.9 | 87 / 0 / 0 | 152 | 3 | 0 |

**OK**
