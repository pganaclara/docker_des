# 20261216-110233-ct3-loc-7

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **14.5 ms** (sd 9.4, 7.5 .. 44.3); first row at 3.2; zero tests 29.1; per event, records included, 15.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.10 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 335 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.3 | 90 / 0 / 0 | 186 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.5 | 45 / 0 / 0 | 141 | 0 | 0 |
| 3 | LR12 | 10 | 3 | 1 | 4 | 0.02 / 3.8 | 180 / 0 / 0 | 231 | 0 | 0 |
| 4 | LR23 | 41 | 3 | 6 | 9 | 0.18 / 4.7 | 405 / 0 / 0 | 228 | 0 | 0 |
| 5 | LC24 | 23 | 1 | 11 | 12 | 0.10 / 0.8 | 540 / 0 / 0 | 138 | 0 | 0 |
| 6 | LR35 | 42 | 2 | 12 | 14 | 0.16 / 4.5 | 630 / 0 / 0 | 183 | 0 | 0 |
| 7 | LC36 | 36 | 1 | 12 | 13 | 0.14 / 1.5 | 585 / 0 / 0 | 140 | 0 | 0 |

**OK**
