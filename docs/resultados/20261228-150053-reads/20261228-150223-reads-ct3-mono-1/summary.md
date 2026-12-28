# 20261228-150223-reads-ct3-mono-1

- problem `supervisor_data_cluster_tool_3.h`, family **MONO**, 1 factor(s), 419 states, 11 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **73.4 ms** (sd 16.3, 60.5 .. 121.9); first row at 10.0; zero tests 10.2; per event, records included, 73.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.11 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | Monolithic | 419 | 11 | 0 | 11 | 0.05 / 72.4 | 495 / 0 / 0 | 586 | 0 | 0 |

**OK**
