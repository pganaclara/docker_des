# 20261216-162247-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **55.6 ms** (sd 2.3, 53.1 .. 62.0); first row at 4.0; zero tests 11.7; per event, records included, 56.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 17.13 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 145 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 28 | 3.52 / 5.1 | 1260 / 0 / 0 | 391 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 284 | 42.86 / 9.5 | 12780 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 308 | 44.77 / 8.3 | 13860 / 0 / 0 | 227 | 0 | 0 |

**OK**
