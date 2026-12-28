# 20261228-133559-ct3-lmod-2

- problem `supervisor_data_cluster_tool_3.h`, family **LMOD**, 2 factor(s), 177 states, 14 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 90 signed records checked
- step: **29.6 ms** (sd 1.2, 27.6 .. 33.0); first row at 0.6; zero tests 10.0; per event, records included, 29.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.69 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 14 tested | — | 0 | — | — | 99 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.01 / 2.3 | 180 / 0 / 0 | 278 | 4 | 0 |
| 2 | S1 | 167 | 10 | 0 | 10 | 0.01 / 28.5 | 450 / 0 / 0 | 554 | 10 | 0 |

**OK**
