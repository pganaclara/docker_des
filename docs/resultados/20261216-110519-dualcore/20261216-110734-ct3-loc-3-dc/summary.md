# 20261216-110734-ct3-loc-3-dc

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **9.6 ms** (sd 2.1, 7.9 .. 21.5); first row at 1.3; zero tests 18.3; per event, records included, 10.0 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.33 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 147 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.03 / 5.8 | 315 / 0 / 0 | 364 | 0 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.22 / 5.0 | 720 / 0 / 0 | 278 | 4 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.32 / 5.8 | 675 / 0 / 0 | 232 | 3 | 0 |

**OK**
