# 20261228-134035-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **12.8 ms** (sd 3.7, 10.1 .. 26.6); first row at 1.3; zero tests 14.7; per event, records included, 13.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.61 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 6 | 0.01 / 6.0 | 270 / 0 / 0 | 361 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 4 | 0.01 / 9.9 | 180 / 0 / 0 | 271 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 3 | 0.02 / 9.0 | 135 / 0 / 0 | 227 | 0 | 0 |

**OK**
