# 20261216-151831-ct3-loc-7-dc

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **15.1 ms** (sd 1.8, 10.7 .. 19.1); first row at 4.6; zero tests 33.4; per event, records included, 15.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.35 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 333 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.9 | 90 / 0 / 0 | 183 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 1.0 | 45 / 0 / 0 | 139 | 0 | 0 |
| 3 | LR12 | 16 | 3 | 0 | 3 | 0.01 / 5.1 | 135 / 0 / 0 | 229 | 0 | 0 |
| 4 | LR23 | 144 | 3 | 0 | 3 | 0.01 / 9.2 | 135 / 0 / 0 | 227 | 0 | 0 |
| 5 | LC24 | 136 | 1 | 0 | 1 | 0.01 / 5.1 | 45 / 0 / 0 | 137 | 0 | 0 |
| 6 | LR35 | 153 | 2 | 0 | 2 | 0.01 / 8.3 | 90 / 0 / 0 | 183 | 0 | 0 |
| 7 | LC36 | 152 | 1 | 0 | 1 | 0.01 / 4.4 | 45 / 0 / 0 | 139 | 0 | 0 |

**OK**
