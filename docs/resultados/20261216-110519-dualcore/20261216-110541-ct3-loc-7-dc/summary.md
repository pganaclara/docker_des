# 20261216-110541-ct3-loc-7-dc

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **12.4 ms** (sd 1.5, 9.5 .. 15.8); first row at 3.3; zero tests 34.0; per event, records included, 13.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.48 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 338 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.6 | 90 / 0 / 0 | 190 | 2 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 1.0 | 45 / 0 / 0 | 144 | 1 | 0 |
| 3 | LR12 | 10 | 3 | 1 | 4 | 0.03 / 5.0 | 180 / 0 / 0 | 235 | 3 | 0 |
| 4 | LR23 | 41 | 3 | 6 | 9 | 0.14 / 5.5 | 405 / 0 / 0 | 228 | 0 | 0 |
| 5 | LC24 | 23 | 1 | 11 | 12 | 0.13 / 1.0 | 540 / 0 / 0 | 141 | 1 | 0 |
| 6 | LR35 | 42 | 2 | 12 | 14 | 0.16 / 5.4 | 630 / 0 / 0 | 184 | 0 | 0 |
| 7 | LC36 | 36 | 1 | 12 | 13 | 0.15 / 1.6 | 585 / 0 / 0 | 143 | 1 | 0 |

**OK**
