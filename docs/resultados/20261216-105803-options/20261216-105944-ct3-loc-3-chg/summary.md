# 20261216-105944-ct3-loc-3-chg

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **8.9 ms** (sd 3.7, 2.0 .. 22.0); first row at 1.5; zero tests 10.5; per event, records included, 9.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.98 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 147 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.02 / 2.2 | 315 / 0 / 0 | 202 | 6 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.21 / 4.0 | 720 / 0 / 0 | 252 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.26 / 4.6 | 675 / 0 / 0 | 220 | 3 | 0 |

**OK**
