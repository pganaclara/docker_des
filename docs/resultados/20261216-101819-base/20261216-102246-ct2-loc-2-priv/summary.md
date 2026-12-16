# 20261216-102246-ct2-loc-2-priv

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **8.9 ms** (sd 4.6, 6.8 .. 31.9); first row at 2.3; zero tests 9.7; per event, records included, 9.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.74 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 15 | 1.86 / 2.8 | 435 / 0 / 0 | 205 | 0 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 13 | 1.85 / 1.7 | 377 / 0 / 0 | 147 | 0 | 0 |

**OK**
