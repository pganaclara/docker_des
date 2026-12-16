# 20261216-144400-ct2-loc-pl-4

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 9 factor(s), 34 states, 23 rows; the plant and 4 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (2814 decisions checked over 201 steps); 804 signed records checked
- step: **16.1 ms** (sd 6.9, 8.8 .. 64.3); first row at 1.4; zero tests 31.6; per event, records included, 16.4 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 100 fired, 3 late (mean 0.2, max 5 ms); 12.7 s waiting, 15.9 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.89 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 23 tested | — | 0 | — | — | 817 | 0 | 0 |
| 1 | LR10 LR12 R1 | 11 | 11 | 0 | 11 | 0.01 / 7.1 | 2211 / 0 / 0 | 2628 | 11 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 2.4 | 603 / 0 / 0 | 1012 | 0 | 0 |
| 3 | LR23 R2 | 8 | 6 | 0 | 6 | 0.01 / 4.1 | 1206 / 0 / 0 | 1611 | 0 | 0 |
| 4 | LC24 C2 | 10 | 3 | 0 | 3 | 0.01 / 2.8 | 603 / 0 / 0 | 1016 | 3 | 0 |

**OK**
