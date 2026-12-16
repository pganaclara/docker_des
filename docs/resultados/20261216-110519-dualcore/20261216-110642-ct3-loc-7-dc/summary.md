# 20261216-110642-ct3-loc-7-dc

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **12.2 ms** (sd 1.8, 10.0 .. 21.3); first row at 3.2; zero tests 31.3; per event, records included, 12.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.40 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 339 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.8 | 90 / 0 / 0 | 188 | 2 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 1.0 | 45 / 0 / 0 | 140 | 0 | 0 |
| 3 | LR12 | 10 | 3 | 1 | 4 | 0.03 / 4.8 | 180 / 0 / 0 | 233 | 3 | 0 |
| 4 | LR23 | 41 | 3 | 6 | 9 | 0.18 / 5.3 | 405 / 0 / 0 | 234 | 3 | 0 |
| 5 | LC24 | 23 | 1 | 11 | 12 | 0.11 / 1.0 | 540 / 0 / 0 | 141 | 1 | 0 |
| 6 | LR35 | 42 | 2 | 12 | 14 | 0.19 / 5.5 | 630 / 0 / 0 | 183 | 0 | 0 |
| 7 | LC36 | 36 | 1 | 12 | 13 | 0.27 / 1.4 | 585 / 0 / 0 | 143 | 1 | 0 |

**OK**
