# 20261202-105029-plan-ct3-loc-3

- problem `supervisor_data_cluster_tool_3.h`, family **LOC**, 11 factor(s), 45 states, 11 rows; the plant and 3 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (8530 decisions checked over 1001 steps); 3003 signed records checked
- step: **13.1 ms** (sd 2.2, 9.0 .. 28.1); first row at 2.6; zero tests 10.1; per event, records included, 27.9 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.37 s here; ESP32-S3 estimate 148.4 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 11 tested | — | 0 | — | — | 3015 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 16 | 4 | 4 | 24 | 2.41 / 5.4 | 504 / 23520 / 0 | 6014 | 4 | 0 |
| 2 | L21 L23 L25 L27 | 23 | 4 | 3 | 30 | 2.95 / 5.5 | 630 / 29400 / 0 | 6008 | 0 | 0 |
| 3 | L31 L35 L37 | 6 | 3 | 0 | 9 | 0.72 / 3.9 | 189 / 8820 / 0 | 5012 | 3 | 0 |

**OK**
