# 20261216-150432-ct2-loc-2-priv

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **10.2 ms** (sd 4.4, 7.8 .. 26.7); first row at 2.5; zero tests 11.1; per event, records included, 10.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.77 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 10 | 6 | 0 | 16 | 2.00 / 4.0 | 464 / 0 / 0 | 234 | 0 | 0 |
| 2 | LR23 LC24 | 13 | 3 | 0 | 16 | 2.65 / 2.3 | 464 / 0 / 0 | 147 | 0 | 0 |

**OK**
