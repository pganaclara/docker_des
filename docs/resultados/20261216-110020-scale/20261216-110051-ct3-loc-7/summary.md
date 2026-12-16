# 20261216-110051-ct3-loc-7

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **14.1 ms** (sd 8.4, 7.4 .. 39.4); first row at 3.0; zero tests 22.7; per event, records included, 14.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.06 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 337 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.2 | 90 / 0 / 0 | 186 | 2 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.6 | 45 / 0 / 0 | 140 | 0 | 0 |
| 3 | LR12 | 10 | 3 | 1 | 4 | 0.03 / 4.1 | 180 / 0 / 0 | 233 | 3 | 0 |
| 4 | LR23 | 41 | 3 | 6 | 9 | 0.14 / 5.0 | 405 / 0 / 0 | 232 | 3 | 0 |
| 5 | LC24 | 23 | 1 | 11 | 12 | 0.16 / 0.9 | 540 / 0 / 0 | 140 | 1 | 0 |
| 6 | LR35 | 42 | 2 | 12 | 14 | 0.15 / 4.8 | 630 / 0 / 0 | 186 | 2 | 0 |
| 7 | LC36 | 36 | 1 | 12 | 13 | 0.14 / 1.3 | 585 / 0 / 0 | 142 | 1 | 0 |

**OK**
