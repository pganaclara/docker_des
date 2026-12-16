# 20261216-150328-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **85.9 ms** (sd 9.1, 74.0 .. 110.7); first row at 12.2; zero tests 10.1; per event, records included, 86.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.61 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.03 / 84.9 | 495 / 0 / 0 | 587 | 0 | 0 |

**OK**
