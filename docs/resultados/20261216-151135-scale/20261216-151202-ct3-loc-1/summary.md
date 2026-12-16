# 20261216-151202-ct3-loc-1

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 7 factor(s), 607 states, 13 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (428 decisions checked over 45 steps); 45 signed records checked
- step: **25.5 ms** (sd 4.6, 20.0 .. 43.9); first row at 0.6; zero tests 12.1; per event, records included, 25.8 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.52 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 13 tested | — | 0 | — | — | 50 | 0 | 0 |
| 1 | LR10 LC11 LR12 LR23 LC24 LR35 LC36 | 607 | 13 | 0 | 13 | 0.03 / 24.3 | 585 / 0 / 0 | 677 | 0 | 0 |

**OK**
