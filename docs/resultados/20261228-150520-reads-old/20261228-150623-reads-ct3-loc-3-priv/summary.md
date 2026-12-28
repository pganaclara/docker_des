# 20261228-150623-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **238.7 ms** (sd 72.5, 70.5 .. 370.8); first row at 20.5; zero tests 13.7; per event, records included, 585.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.25 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 145 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 19.76 / 5.7 | 56 / 1204 / 0 | 363 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 201.91 / 9.0 | 568 / 12212 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 217.71 / 8.4 | 616 / 13244 / 0 | 227 | 0 | 0 |

**OK**
