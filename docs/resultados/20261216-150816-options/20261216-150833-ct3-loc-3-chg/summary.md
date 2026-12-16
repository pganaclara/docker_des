# 20261216-150833-ct3-loc-3-chg

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **11.9 ms** (sd 3.3, 1.9 .. 16.2); first row at 2.3; zero tests 9.8; per event, records included, 12.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.73 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 6 | 0.01 / 2.6 | 270 / 0 / 0 | 193 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 4 | 0.02 / 9.8 | 180 / 0 / 0 | 255 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 3 | 0.03 / 8.9 | 135 / 0 / 0 | 215 | 0 | 0 |

**OK**
