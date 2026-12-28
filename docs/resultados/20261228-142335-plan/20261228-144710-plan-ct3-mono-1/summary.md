# 20261228-144710-plan-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 1001 signed records checked
- step: **59.1 ms** (sd 1.2, 57.0 .. 62.3); first row at 8.4; zero tests 6.7; per event, records included, 70.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.73 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 1005 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.01 / 58.4 | 231 / 10780 / 0 | 13014 | 0 | 0 |

**OK**
