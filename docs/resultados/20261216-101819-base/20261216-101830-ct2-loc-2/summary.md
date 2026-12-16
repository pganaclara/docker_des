# 20261216-101830-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **8.2 ms** (sd 8.9, 4.6 .. 40.1); first row at 0.7; zero tests 10.5; per event, records included, 8.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.27 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.03 / 2.5 | 174 / 0 / 0 | 205 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.02 / 1.5 | 116 / 0 / 0 | 147 | 0 | 0 |

**OK**
