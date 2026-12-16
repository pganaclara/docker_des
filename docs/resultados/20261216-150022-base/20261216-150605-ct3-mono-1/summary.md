# 20261216-150605-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **85.6 ms** (sd 11.3, 67.4 .. 121.8); first row at 12.7; zero tests 10.9; per event, records included, 85.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.25 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.03 / 84.4 | 495 / 0 / 0 | 587 | 0 | 0 |

**OK**
