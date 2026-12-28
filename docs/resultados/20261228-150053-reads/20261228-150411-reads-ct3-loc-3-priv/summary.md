# 20261228-150411-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **151.0 ms** (sd 70.1, 72.5 .. 303.6); first row at 11.3; zero tests 13.2; per event, records included, 468.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.97 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 145 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 10.77 / 5.0 | 56 / 1204 / 0 | 362 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 123.32 / 8.3 | 568 / 12212 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 140.58 / 7.3 | 616 / 13244 / 0 | 227 | 0 | 0 |

**OK**
