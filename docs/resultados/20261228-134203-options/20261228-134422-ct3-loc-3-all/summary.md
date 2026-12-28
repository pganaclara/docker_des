# 20261228-134422-ct3-loc-3-all

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 3 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **9.9 ms** (sd 1.9, 8.5 .. 17.5); first row at 1.2; zero tests 11.4; per event, records included, 10.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.56 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 22 | 6 | 0 | 6 | 0.01 / 4.6 | 270 / 0 / 0 | 361 | 0 | 0 |
| 2 | LR23 LC24 | 280 | 4 | 0 | 4 | 0.01 / 8.1 | 180 / 0 / 0 | 271 | 0 | 0 |
| 3 | LR35 LC36 | 305 | 3 | 0 | 3 | 0.01 / 7.2 | 135 / 0 / 0 | 227 | 0 | 0 |

**OK**
