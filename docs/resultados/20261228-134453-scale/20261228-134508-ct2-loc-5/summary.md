# 20261228-134508-ct2-loc-5

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **5.9 ms** (sd 7.6, 4.0 .. 44.8); first row at 1.4; zero tests 8.1; per event, records included, 6.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.12 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 161 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 0.9 | 58 / 0 / 0 | 122 | 2 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.00 / 0.4 | 29 / 0 / 0 | 88 | 0 | 0 |
| 3 | LR12 | 4 | 3 | 0 | 3 | 0.00 / 2.0 | 87 / 0 / 0 | 147 | 0 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.01 / 1.1 | 58 / 0 / 0 | 117 | 0 | 0 |
| 5 | LC24 | 8 | 1 | 0 | 1 | 0.00 / 1.0 | 29 / 0 / 0 | 92 | 1 | 0 |

**OK**
