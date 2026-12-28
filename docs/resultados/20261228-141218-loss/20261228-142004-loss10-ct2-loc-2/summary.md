# 20261228-142004-loss10-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **381.2 ms** (sd 456.6, 4.5 .. 2044.6); first row at 0.6; zero tests 6.1; per event, records included, 631.8 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.21 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 89 | 4 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 6 | 0.01 / 2.8 | 174 / 0 / 0 | 276 | 17 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 3 | 0.01 / 1.4 | 87 / 0 / 0 | 182 | 7 | 0 |

**OK**
