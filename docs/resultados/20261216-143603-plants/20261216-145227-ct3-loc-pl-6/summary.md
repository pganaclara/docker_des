# 20261216-145227-ct3-loc-pl-6

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 13 factor(s), 624 states, 35 rows; the plant and 6 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (4422 decisions checked over 201 steps); 1206 signed records checked
- step: **34.0 ms** (sd 13.8, 20.8 .. 80.7); first row at 4.7; zero tests 80.0; per event, records included, 34.9 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 99 fired, 12 late (mean 0.7, max 12 ms); 5.9 s waiting, 12.8 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 4.36 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 35 tested | — | 0 | — | — | 1222 | 0 | 0 |
| 1 | LR10 LR12 R1 | 23 | 11 | 0 | 11 | 0.01 / 11.7 | 2211 / 0 / 0 | 2617 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 2.7 | 603 / 0 / 0 | 1012 | 0 | 0 |
| 3 | LR23 R2 | 148 | 9 | 0 | 9 | 0.02 / 13.9 | 1809 / 0 / 0 | 2213 | 0 | 0 |
| 4 | LC24 C2 | 138 | 3 | 0 | 3 | 0.02 / 7.8 | 603 / 0 / 0 | 1011 | 0 | 0 |
| 5 | LR35 R3 | 156 | 6 | 0 | 6 | 0.02 / 12.9 | 1206 / 0 / 0 | 1611 | 0 | 0 |
| 6 | LC36 C3 | 154 | 3 | 0 | 3 | 0.02 / 7.2 | 603 / 0 / 0 | 1013 | 0 | 0 |

**OK**
