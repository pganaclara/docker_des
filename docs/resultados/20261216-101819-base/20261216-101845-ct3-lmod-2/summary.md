# 20261216-101845-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 14 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 90 signed records checked
- step: **41.6 ms** (sd 4.7, 34.7 .. 52.8); first row at 0.8; zero tests 13.9; per event, records included, 41.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.86 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 14 tested | — | 0 | — | — | 97 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 2.9 | 180 / 0 / 0 | 272 | 0 | 0 |
| 2 | S1 | 167 | 10 | 0 | 10 | 0.02 / 40.0 | 450 / 0 / 0 | 542 | 0 | 0 |

**OK**
