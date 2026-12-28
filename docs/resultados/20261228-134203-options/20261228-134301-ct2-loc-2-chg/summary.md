# 20261228-134301-ct2-loc-2-chg

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; changed rows, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **3.2 ms** (sd 1.0, 1.2 .. 4.7); first row at 0.6; zero tests 3.1; per event, records included, 3.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.22 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 67 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.00 / 1.3 | 174 / 0 / 0 | 152 | 6 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.00 / 0.9 | 87 / 0 / 0 | 122 | 3 | 0 |

**OK**
