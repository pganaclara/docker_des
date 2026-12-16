# 20261216-102146-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 10 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **12.0 ms** (sd 9.6, 7.0 .. 41.1); first row at 0.7; zero tests 14.7; per event, records included, 12.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.31 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 10 tested | — | 0 | — | — | 65 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 3.2 | 116 / 0 / 0 | 176 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 5.3 | 174 / 0 / 0 | 234 | 0 | 0 |

**OK**
