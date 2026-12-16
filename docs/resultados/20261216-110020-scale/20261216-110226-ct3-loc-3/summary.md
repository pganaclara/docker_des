# 20261216-110226-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **12.9 ms** (sd 10.1, 7.8 .. 47.9); first row at 1.1; zero tests 18.5; per event, records included, 14.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.18 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.03 / 5.2 | 315 / 0 / 0 | 363 | 0 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.21 / 4.8 | 720 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.25 / 5.0 | 675 / 0 / 0 | 227 | 0 | 0 |

**OK**
