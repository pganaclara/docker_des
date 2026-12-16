# 20261216-150922-ct2-loc-2-chg

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; changed rows, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **5.0 ms** (sd 1.8, 1.9 .. 10.8); first row at 0.7; zero tests 5.1; per event, records included, 5.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.32 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 1.7 | 174 / 0 / 0 | 144 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 1.2 | 87 / 0 / 0 | 117 | 0 | 0 |

**OK**
