# 20261216-150351-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **14.1 ms** (sd 2.7, 11.5 .. 27.6); first row at 1.5; zero tests 16.9; per event, records included, 14.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.75 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 6 | 0.01 / 6.0 | 270 / 0 / 0 | 362 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 4 | 0.02 / 11.2 | 180 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 3 | 0.02 / 10.1 | 135 / 0 / 0 | 232 | 3 | 0 |

**OK**
