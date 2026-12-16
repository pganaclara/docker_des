# 20261216-110634-ct3-loc-3-dc

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **9.0 ms** (sd 1.2, 6.8 .. 13.0); first row at 1.1; zero tests 20.3; per event, records included, 9.3 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.23 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.02 / 5.1 | 315 / 0 / 0 | 370 | 6 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.20 / 4.8 | 720 / 0 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.27 / 5.2 | 675 / 0 / 0 | 232 | 3 | 0 |

**OK**
