# 20261228-134657-ct2-loc-5

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **6.4 ms** (sd 7.7, 4.0 .. 45.7); first row at 1.5; zero tests 11.6; per event, records included, 6.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.12 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 159 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 0.9 | 58 / 0 / 0 | 117 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.00 / 0.4 | 29 / 0 / 0 | 90 | 0 | 0 |
| 3 | LR12 | 4 | 3 | 0 | 3 | 0.01 / 2.1 | 87 / 0 / 0 | 152 | 3 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.00 / 1.0 | 58 / 0 / 0 | 118 | 0 | 0 |
| 5 | LC24 | 8 | 1 | 0 | 1 | 0.00 / 0.9 | 29 / 0 / 0 | 92 | 1 | 0 |

**OK**
