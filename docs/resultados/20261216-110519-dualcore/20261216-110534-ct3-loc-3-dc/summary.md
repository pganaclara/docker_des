# 20261216-110534-ct3-loc-3-dc

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **10.1 ms** (sd 1.1, 7.8 .. 13.4); first row at 1.4; zero tests 20.1; per event, records included, 10.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.18 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.03 / 5.8 | 315 / 0 / 0 | 363 | 0 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.22 / 5.3 | 720 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.26 / 6.1 | 675 / 0 / 0 | 227 | 0 | 0 |

**OK**
