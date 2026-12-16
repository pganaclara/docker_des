# 20261216-102252-ct3-loc-3-priv

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **25.8 ms** (sd 2.3, 21.8 .. 34.1); first row at 4.3; zero tests 15.1; per event, records included, 26.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 6.07 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 3.50 / 6.0 | 1035 / 0 / 0 | 376 | 6 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 14.88 / 4.7 | 3600 / 0 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 17.52 / 5.1 | 4185 / 0 / 0 | 227 | 0 | 0 |

**OK**
