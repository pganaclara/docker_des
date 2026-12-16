# 20261216-105933-ct2-loc-2-chg

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; changed rows, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **3.5 ms** (sd 1.0, 1.4 .. 5.4); first row at 0.6; zero tests 3.5; per event, records included, 3.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.22 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.02 / 1.1 | 174 / 0 / 0 | 129 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.02 / 1.0 | 116 / 0 / 0 | 115 | 0 | 0 |

**OK**
