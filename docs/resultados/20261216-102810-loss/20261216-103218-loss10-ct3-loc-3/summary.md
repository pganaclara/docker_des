# 20261216-103218-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **860.8 ms** (sd 993.2, 17.6 .. 4867.7); first row at 3.9; zero tests 10.4; per event, records included, 1204.3 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 5.18 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 216 | 12 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 2.55 / 4.4 | 1035 / 0 / 0 | 474 | 23 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 11.08 / 3.7 | 3600 / 0 / 0 | 368 | 21 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 13.32 / 4.1 | 4185 / 0 / 0 | 305 | 13 | 0 |

**OK**
