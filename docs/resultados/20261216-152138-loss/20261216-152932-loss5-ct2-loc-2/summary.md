# 20261216-152932-loss5-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **236.6 ms** (sd 445.0, 4.8 .. 2053.3); first row at 0.7; zero tests 7.7; per event, records included, 348.2 ms
- frames dropped: 5 %
- boot of the supervisor nodes (initial state and stock): 0.20 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 80 | 2 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 3.3 | 174 / 0 / 0 | 255 | 11 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 1.6 | 87 / 0 / 0 | 167 | 4 | 0 |

**OK**
