# 20261228-134706-ct3-loc-1

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **19.7 ms** (sd 1.1, 18.3 .. 23.6); first row at 0.4; zero tests 9.0; per event, records included, 19.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.46 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | LR10 LC11 LR12 LR23 LC24 LR35 LC36 | 607 | 13 | 0 | 13 | 0.02 / 18.9 | 585 / 0 / 0 | 677 | 0 | 0 |

**OK**
