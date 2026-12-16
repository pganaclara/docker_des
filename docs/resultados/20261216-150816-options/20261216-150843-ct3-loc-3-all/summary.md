# 20261216-150843-ct3-loc-3-all

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **12.9 ms** (sd 2.5, 10.2 .. 21.9); first row at 1.5; zero tests 14.6; per event, records included, 13.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.75 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 145 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 6 | 0.01 / 5.5 | 270 / 0 / 0 | 370 | 6 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 4 | 0.01 / 10.5 | 180 / 0 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 3 | 0.01 / 9.7 | 135 / 0 / 0 | 227 | 0 | 0 |

**OK**
