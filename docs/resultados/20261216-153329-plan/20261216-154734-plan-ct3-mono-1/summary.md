# 20261216-154734-plan-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 1001 signed records checked
- step: **76.1 ms** (sd 5.1, 59.2 .. 108.2); first row at 10.8; zero tests 10.2; per event, records included, 89.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.89 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 1006 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.02 / 74.8 | 231 / 10780 / 0 | 13015 | 0 | 0 |

**OK**
