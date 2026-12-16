# 20261216-110412-ct3-loc-7

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **16.7 ms** (sd 9.6, 10.8 .. 46.5); first row at 3.4; zero tests 31.0; per event, records included, 18.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.22 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 333 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.4 | 90 / 0 / 0 | 187 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 0.8 | 45 / 0 / 0 | 141 | 0 | 0 |
| 3 | LR12 | 10 | 3 | 1 | 4 | 0.07 / 4.9 | 180 / 0 / 0 | 228 | 0 | 0 |
| 4 | LR23 | 41 | 3 | 6 | 9 | 0.16 / 5.5 | 405 / 0 / 0 | 229 | 0 | 0 |
| 5 | LC24 | 23 | 1 | 11 | 12 | 0.12 / 1.2 | 540 / 0 / 0 | 139 | 0 | 0 |
| 6 | LR35 | 42 | 2 | 12 | 14 | 0.18 / 6.1 | 630 / 0 / 0 | 184 | 0 | 0 |
| 7 | LC36 | 36 | 1 | 12 | 13 | 0.22 / 1.5 | 585 / 0 / 0 | 140 | 0 | 0 |

**OK**
