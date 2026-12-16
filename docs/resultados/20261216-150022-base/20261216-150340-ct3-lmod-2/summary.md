# 20261216-150340-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 14 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 90 signed records checked
- step: **41.3 ms** (sd 5.1, 28.7 .. 48.9); first row at 0.7; zero tests 13.9; per event, records included, 41.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.85 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 14 tested | — | 0 | — | — | 97 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 2.8 | 180 / 0 / 0 | 272 | 0 | 0 |
| 2 | S1 | 167 | 10 | 0 | 10 | 0.02 / 39.8 | 450 / 0 / 0 | 542 | 0 | 0 |

**OK**
