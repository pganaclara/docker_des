# 20261228-150520-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **220.3 ms** (sd 50.6, 76.7 .. 287.4); first row at 20.5; zero tests 14.1; per event, records included, 548.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.09 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 19.91 / 5.1 | 56 / 1204 / 0 | 364 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 191.62 / 8.6 | 568 / 12212 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 201.96 / 8.4 | 616 / 13244 / 0 | 232 | 3 | 0 |

**OK**
