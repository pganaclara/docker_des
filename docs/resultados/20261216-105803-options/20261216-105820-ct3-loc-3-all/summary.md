# 20261216-105820-ct3-loc-3-all

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 158 states, 13 rows; the plant and 3 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 135 signed records checked
- step: **12.1 ms** (sd 10.8, 6.8 .. 44.7); first row at 1.1; zero tests 19.2; per event, records included, 12.4 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.94 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 144 | 0 | 0 |
| 1 | LR10 LC11 LR12 | 16 | 6 | 1 | 7 | 0.02 / 5.0 | 315 / 0 / 0 | 363 | 0 | 0 |
| 2 | LR23 LC24 | 64 | 4 | 12 | 16 | 0.19 / 4.3 | 720 / 0 / 0 | 272 | 0 | 0 |
| 3 | LR35 LC36 | 78 | 3 | 12 | 15 | 0.35 / 4.6 | 675 / 0 / 0 | 227 | 0 | 0 |

**OK**
