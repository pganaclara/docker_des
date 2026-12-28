# 20261228-133904-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **50.6 ms** (sd 6.7, 44.8 .. 64.7); first row at 3.4; zero tests 10.3; per event, records included, 377.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.04 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 2.98 / 4.5 | 56 / 1204 / 0 | 370 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 37.03 / 8.2 | 568 / 12212 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 41.18 / 7.1 | 616 / 13244 / 0 | 227 | 0 | 0 |

**OK**
