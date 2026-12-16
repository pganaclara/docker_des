# 20261216-150318-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **8.9 ms** (sd 7.5, 5.3 .. 36.1); first row at 0.7; zero tests 11.1; per event, records included, 9.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.36 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 67 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 3.7 | 174 / 0 / 0 | 242 | 6 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 1.8 | 87 / 0 / 0 | 152 | 3 | 0 |

**OK**
