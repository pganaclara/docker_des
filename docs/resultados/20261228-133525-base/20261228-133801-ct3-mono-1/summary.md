# 20261228-133801-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **63.2 ms** (sd 2.6, 60.2 .. 73.9); first row at 9.0; zero tests 7.9; per event, records included, 63.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.02 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.03 / 62.3 | 495 / 0 / 0 | 586 | 0 | 0 |

**OK**
