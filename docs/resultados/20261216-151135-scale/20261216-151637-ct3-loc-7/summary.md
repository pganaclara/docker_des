# 20261216-151637-ct3-loc-7

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 315 signed records checked
- step: **17.8 ms** (sd 3.9, 12.7 .. 29.5); first row at 4.4; zero tests 33.9; per event, records included, 18.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.40 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 333 | 0 | 0 |
| 1 | LR10 | 3 | 2 | 0 | 2 | 0.01 / 1.5 | 90 / 0 / 0 | 185 | 0 | 0 |
| 2 | LC11 | 3 | 1 | 0 | 1 | 0.01 / 1.0 | 45 / 0 / 0 | 137 | 0 | 0 |
| 3 | LR12 | 16 | 3 | 0 | 3 | 0.01 / 5.9 | 135 / 0 / 0 | 229 | 0 | 0 |
| 4 | LR23 | 144 | 3 | 0 | 3 | 0.01 / 10.3 | 135 / 0 / 0 | 228 | 0 | 0 |
| 5 | LC24 | 136 | 1 | 0 | 1 | 0.01 / 5.7 | 45 / 0 / 0 | 138 | 0 | 0 |
| 6 | LR35 | 153 | 2 | 0 | 2 | 0.01 / 9.1 | 90 / 0 / 0 | 183 | 0 | 0 |
| 7 | LC36 | 152 | 1 | 0 | 1 | 0.01 / 4.8 | 45 / 0 / 0 | 139 | 0 | 0 |

**OK**
