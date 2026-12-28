# 20261228-135348-ct3-loc-pl-6

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 13 factor(s), 624 states, 35 rows; the plant and 6 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (4422 decisions checked over 201 steps); 1206 signed records checked
- step: **17.9 ms** (sd 7.6, 13.1 .. 58.6); first row at 3.1; zero tests 39.5; per event, records included, 18.3 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 99 fired, 1 late (mean 0.2, max 4 ms); 7.6 s waiting, 11.3 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.70 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 35 tested | — | 0 | — | — | 1224 | 0 | 0 |
| 1 | LR10 LR12 R1 | 23 | 11 | 0 | 11 | 0.01 / 8.2 | 2211 / 0 / 0 | 2615 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 2.2 | 603 / 0 / 0 | 1012 | 3 | 0 |
| 3 | LR23 R2 | 148 | 9 | 0 | 9 | 0.01 / 9.4 | 1809 / 0 / 0 | 2213 | 0 | 0 |
| 4 | LC24 C2 | 138 | 3 | 0 | 3 | 0.01 / 4.9 | 603 / 0 / 0 | 1008 | 0 | 0 |
| 5 | LR35 R3 | 156 | 6 | 0 | 6 | 0.01 / 8.6 | 1206 / 0 / 0 | 1610 | 0 | 0 |
| 6 | LC36 C3 | 154 | 3 | 0 | 3 | 0.01 / 4.8 | 603 / 0 / 0 | 1012 | 3 | 0 |

**OK**
