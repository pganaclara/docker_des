# 20261216-153025-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **694.0 ms** (sd 618.9, 53.0 .. 2279.1); first row at 4.8; zero tests 11.1; per event, records included, 1129.8 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 16.63 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 225 | 16 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.40 / 4.6 | 1260 / 0 / 0 | 514 | 36 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 42.85 / 9.1 | 12780 / 0 / 0 | 377 | 24 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 48.46 / 8.5 | 13860 / 0 / 0 | 307 | 13 | 0 |

**OK**
