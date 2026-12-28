# 20261228-133856-ct2-loc-2-priv

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **6.9 ms** (sd 0.9, 5.7 .. 8.7); first row at 1.7; zero tests 7.2; per event, records included, 23.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.05 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 16 | 1.26 / 3.0 | 32 / 432 / 0 | 234 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 16 | 1.68 / 1.6 | 32 / 432 / 0 | 147 | 0 | 0 |

**OK**
