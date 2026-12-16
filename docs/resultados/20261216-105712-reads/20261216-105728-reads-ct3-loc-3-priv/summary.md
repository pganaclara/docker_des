# 20261216-105728-reads-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **20.1 ms** (sd 1.9, 18.2 .. 26.2); first row at 3.5; zero tests 11.7; per event, records included, 20.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 5.22 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 2.77 / 4.6 | 1035 / 0 / 0 | 369 | 0 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 11.62 / 3.9 | 3600 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 13.81 / 4.0 | 4185 / 0 / 0 | 227 | 0 | 0 |

**OK**
