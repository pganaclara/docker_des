# 20261202-104727-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **8.2 ms** (sd 1.3, 5.6 .. 24.2); first row at 2.1; zero tests 5.9; per event, records included, 14.4 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.16 s here; ESP32-S3 estimate 64.1 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 13 | 0.97 / 4.9 | 273 / 12740 / 0 | 6008 | 0 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 9 | 0.71 / 3.9 | 189 / 8820 / 0 | 5007 | 0 | 0 |

**OK**
