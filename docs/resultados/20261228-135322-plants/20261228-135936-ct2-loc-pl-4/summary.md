# 20261228-135936-ct2-loc-pl-4

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 9 factor(s), 34 states, 23 rows; the plant and 4 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (2814 decisions checked over 201 steps); 804 signed records checked
- step: **10.2 ms** (sd 1.0, 9.1 .. 13.0); first row at 1.3; zero tests 20.0; per event, records included, 10.5 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 100 fired, 0 late (mean 0.1, max 2 ms); 13.3 s waiting, 15.4 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 2.39 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 23 tested | — | 0 | — | — | 818 | 0 | 0 |
| 1 | LR10 LR12 R1 | 11 | 11 | 0 | 11 | 0.01 / 6.0 | 2211 / 0 / 0 | 2628 | 11 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 1.9 | 603 / 0 / 0 | 1011 | 0 | 0 |
| 3 | LR23 R2 | 8 | 6 | 0 | 6 | 0.01 / 3.5 | 1206 / 0 / 0 | 1611 | 0 | 0 |
| 4 | LC24 C2 | 10 | 3 | 0 | 3 | 0.01 / 2.1 | 603 / 0 / 0 | 1014 | 3 | 0 |

**OK**
