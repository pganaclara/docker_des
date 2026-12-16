# 20261216-150715-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **66.7 ms** (sd 6.0, 51.4 .. 78.9); first row at 4.5; zero tests 13.0; per event, records included, 67.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 19.37 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 145 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 4.04 / 5.9 | 1260 / 0 / 0 | 394 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 48.56 / 10.2 | 12780 / 0 / 0 | 277 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 52.15 / 9.2 | 13860 / 0 / 0 | 227 | 0 | 0 |

**OK**
