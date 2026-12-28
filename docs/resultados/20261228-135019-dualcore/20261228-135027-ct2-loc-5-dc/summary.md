# 20261228-135027-ct2-loc-5-dc

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 23 states, 9 rows; the plant and 5 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 145 signed records checked
- step: **4.7 ms** (sd 0.3, 4.0 .. 5.6); first row at 1.5; zero tests 10.5; per event, records included, 5.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.12 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 9 tested | — | 0 | — | — | 158 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.00 / 0.9 | 58 / 0 / 0 | 119 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.00 / 0.5 | 29 / 0 / 0 | 89 | 0 | 0 |
| 3 | LR12 | 4 | 3 | 0 | 3 | 0.00 / 1.9 | 87 / 0 / 0 | 146 | 0 | 0 |
| 4 | LR23 | 5 | 2 | 0 | 2 | 0.00 / 1.2 | 58 / 0 / 0 | 117 | 0 | 0 |
| 5 | LC24 | 8 | 1 | 0 | 1 | 0.00 / 0.8 | 29 / 0 / 0 | 89 | 0 | 0 |

**OK**
