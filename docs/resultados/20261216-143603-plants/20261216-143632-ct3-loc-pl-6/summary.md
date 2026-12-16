# 20261216-143632-ct3-loc-pl-6

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 13 factor(s), 624 states, 35 rows; the plant and 6 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (4422 decisions checked over 201 steps); 1206 signed records checked
- step: **31.5 ms** (sd 12.9, 18.5 .. 73.8); first row at 4.5; zero tests 72.0; per event, records included, 32.1 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 99 fired, 2 late (mean 0.2, max 6 ms); 6.1 s waiting, 12.5 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 3.73 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 35 tested | — | 0 | — | — | 1226 | 0 | 0 |
| 1 | LR10 LR12 R1 | 23 | 11 | 0 | 11 | 0.01 / 11.2 | 2211 / 0 / 0 | 2615 | 0 | 0 |
| 2 | LC11 C1 | 5 | 3 | 0 | 3 | 0.01 / 2.8 | 603 / 0 / 0 | 1018 | 3 | 0 |
| 3 | LR23 R2 | 148 | 9 | 0 | 9 | 0.02 / 13.0 | 1809 / 0 / 0 | 2224 | 9 | 0 |
| 4 | LC24 C2 | 138 | 3 | 0 | 3 | 0.03 / 7.4 | 603 / 0 / 0 | 1014 | 3 | 0 |
| 5 | LR35 R3 | 156 | 6 | 0 | 6 | 0.02 / 12.3 | 1206 / 0 / 0 | 1614 | 0 | 0 |
| 6 | LC36 C3 | 154 | 3 | 0 | 3 | 0.03 / 7.1 | 603 / 0 / 0 | 1017 | 3 | 0 |

**OK**
