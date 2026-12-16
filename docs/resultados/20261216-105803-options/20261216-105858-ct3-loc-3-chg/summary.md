# 20261216-105858-ct3-loc-3-chg

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **7.4 ms** (sd 4.3, 1.7 .. 23.2); first row at 1.6; zero tests 8.3; per event, records included, 7.7 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.95 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.02 / 1.8 | 315 / 0 / 0 | 202 | 6 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.17 / 3.5 | 720 / 0 / 0 | 253 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.21 / 3.8 | 675 / 0 / 0 | 220 | 3 | 0 |

**OK**
