# 20261216-105938-ct2-loc-2-all

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; no option
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **6.0 ms** (sd 4.9, 4.3 .. 30.9); first row at 0.6; zero tests 8.0; per event, records included, 6.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.21 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 67 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.02 / 2.4 | 174 / 0 / 0 | 212 | 5 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.02 / 1.5 | 116 / 0 / 0 | 152 | 3 | 0 |

**OK**
