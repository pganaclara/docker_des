# 20261216-162545-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **53.9 ms** (sd 1.7, 50.2 .. 59.3); first row at 3.8; zero tests 10.8; per event, records included, 54.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 16.72 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.34 / 4.7 | 1260 / 0 / 0 | 398 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 40.24 / 8.9 | 12780 / 0 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 44.17 / 7.9 | 13860 / 0 / 0 | 227 | 0 | 0 |

**OK**
