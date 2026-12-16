# 20261216-103150-loss10-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 5 factor(s), 18 states, 8 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 58 signed records checked
- step: **587.5 ms** (sd 690.7, 4.7 .. 2259.2); first row at 0.7; zero tests 7.6; per event, records included, 830.2 ms
- frames dropped: 10 %
- boot of the supervisor nodes (initial state and stock): 0.30 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 8 tested | — | 0 | — | — | 97 | 6 | 0 |
| 1 | LR10 LC11 LR12 | 9 | 5 | 1 | 6 | 0.02 / 2.4 | 174 / 0 / 0 | 249 | 11 | 0 |
| 2 | LR23 LC24 | 9 | 3 | 1 | 4 | 0.03 / 1.5 | 116 / 0 / 0 | 197 | 13 | 0 |

**OK**
