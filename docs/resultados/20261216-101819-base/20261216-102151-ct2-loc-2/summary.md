# 20261216-102151-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **7.0 ms** (sd 7.0, 4.7 .. 42.5); first row at 0.6; zero tests 10.9; per event, records included, 7.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.26 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.02 / 2.6 | 174 / 0 / 0 | 205 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.02 / 1.5 | 116 / 0 / 0 | 147 | 0 | 0 |

**OK**
