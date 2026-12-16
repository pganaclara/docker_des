# 20261216-105951-ct3-loc-3-all

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **13.3 ms** (sd 10.8, 6.9 .. 44.2); first row at 1.2; zero tests 17.4; per event, records included, 13.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.97 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 146 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.02 / 4.9 | 315 / 0 / 0 | 370 | 6 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.19 / 4.6 | 720 / 0 / 0 | 273 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.20 / 4.8 | 675 / 0 / 0 | 232 | 3 | 0 |

**OK**
