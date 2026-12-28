# 20261228-140003-ct3-loc-pl-6

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 13 factor(s), 624 states, 35 rows; the plant and 6 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (4422 decisions checked over 201 steps); 1206 signed records checked
- step: **20.9 ms** (sd 9.5, 13.6 .. 63.6); first row at 3.6; zero tests 45.9; per event, records included, 21.6 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 99 fired, 4 late (mean 0.3, max 4 ms); 7.2 s waiting, 11.6 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.75 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 35 tested | — | 0 | — | — | 1223 | 0 | 0 |
| 1 | LR10 LR12 R1 | 23 | 11 | 0 | 11 | 0.01 / 8.7 | 2211 / 0 / 0 | 2617 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 2.4 | 603 / 0 / 0 | 1015 | 3 | 0 |
| 3 | LR23 R2 | 148 | 9 | 0 | 9 | 0.01 / 10.3 | 1809 / 0 / 0 | 2215 | 0 | 0 |
| 4 | LC24 C2 | 138 | 3 | 0 | 3 | 0.01 / 5.8 | 603 / 0 / 0 | 1010 | 0 | 0 |
| 5 | LR35 R3 | 156 | 6 | 0 | 6 | 0.01 / 9.7 | 1206 / 0 / 0 | 1612 | 0 | 0 |
| 6 | LC36 C3 | 154 | 3 | 0 | 3 | 0.01 / 5.2 | 603 / 0 / 0 | 1011 | 0 | 0 |

**OK**
