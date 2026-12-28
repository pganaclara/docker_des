# 20261228-133745-ct2-lmod-2

- problem `supervisor_data_cluster_tool_2.h`, family **LMOD**, 2 factor(s), 28 states, 10 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **6.3 ms** (sd 4.1, 5.4 .. 26.9); first row at 0.6; zero tests 7.3; per event, records included, 6.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.23 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 10 tested | — | 0 | — | — | 67 | 0 | 0 |
| 1 | S0 | 10 | 4 | 0 | 4 | 0.00 / 2.2 | 116 / 0 / 0 | 182 | 4 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 3.7 | 174 / 0 / 0 | 242 | 6 | 0 |

**OK**
