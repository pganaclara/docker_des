# 20261228-133738-ct2-mono-1

- problem `supervisor_data_cluster_tool_2.h`, family **MONO**, 1 factor(s), 45 states, 7 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 28 steps; decisions **PASS** (171 decisions checked over 29 steps); 29 signed records checked
- step: **7.9 ms** (sd 0.6, 7.0 .. 9.0); first row at 1.3; zero tests 5.1; per event, records included, 8.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.33 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 33 | 0 | 0 |
| 1 | Monolithic | 45 | 7 | 0 | 7 | 0.01 / 7.2 | 203 / 0 / 0 | 262 | 0 | 0 |

**OK**
