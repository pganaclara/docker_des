# 20261216-101835-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **92.0 ms** (sd 10.5, 72.1 .. 110.6); first row at 13.1; zero tests 11.0; per event, records included, 92.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.36 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.03 / 90.6 | 495 / 0 / 0 | 587 | 0 | 0 |

**OK**
