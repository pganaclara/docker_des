# 20261216-144428-ct3-loc-pl-6

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 13 factor(s), 624 states, 35 rows; the plant and 6 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (4422 decisions checked over 201 steps); 1206 signed records checked
- step: **28.6 ms** (sd 13.3, 17.4 .. 73.3); first row at 4.0; zero tests 67.6; per event, records included, 29.4 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 99 fired, 7 late (mean 0.4, max 9 ms); 6.3 s waiting, 12.2 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.04 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 35 tested | — | 0 | — | — | 1222 | 0 | 0 |
| 1 | LR10 LR12 R1 | 23 | 11 | 0 | 11 | 0.01 / 10.0 | 2211 / 0 / 0 | 2614 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 2.4 | 603 / 0 / 0 | 1011 | 0 | 0 |
| 3 | LR23 R2 | 148 | 9 | 0 | 9 | 0.01 / 11.9 | 1809 / 0 / 0 | 2213 | 0 | 0 |
| 4 | LC24 C2 | 138 | 3 | 0 | 3 | 0.01 / 6.4 | 603 / 0 / 0 | 1010 | 0 | 0 |
| 5 | LR35 R3 | 156 | 6 | 0 | 6 | 0.01 / 10.8 | 1206 / 0 / 0 | 1612 | 0 | 0 |
| 6 | LC36 C3 | 154 | 3 | 0 | 3 | 0.01 / 6.4 | 603 / 0 / 0 | 1011 | 0 | 0 |

**OK**
