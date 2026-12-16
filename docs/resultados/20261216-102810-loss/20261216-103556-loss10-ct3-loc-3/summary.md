# 20261216-103556-loss10-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **855.7 ms** (sd 1090.1, 17.8 .. 4817.2); first row at 4.8; zero tests 12.0; per event, records included, 1195.2 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 5.31 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 224 | 13 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 23 | 2.80 / 4.6 | 1035 / 0 / 0 | 486 | 36 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 80 | 12.12 / 4.0 | 3600 / 0 / 0 | 371 | 26 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 93 | 14.18 / 4.3 | 4185 / 0 / 0 | 301 | 12 | 0 |

**OK**
