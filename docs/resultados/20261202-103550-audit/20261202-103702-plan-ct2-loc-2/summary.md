# 20261202-103702-plan-ct2-loc-2

- problem `supervisor_data_cluster_tool_2.h`, family **LOC**, 7 factor(s), 15 states, 7 rows; the plant and 2 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (5425 decisions checked over 1001 steps); 2002 signed records checked
- step: **9.1 ms** (sd 2.1, 6.5 .. 27.4); first row at 2.2; zero tests 6.6; per event, records included, 15.2 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.16 s here; ESP32-S3 estimate 64.1 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 7 tested | — | 0 | — | — | 2009 | 0 | 0 |
| 1 | L11 L13 L15 L17 | 9 | 4 | 0 | 13 | 1.02 / 5.2 | 273 / 12740 / 0 | 6008 | 0 | 0 |
| 2 | L21 L25 L27 | 6 | 3 | 0 | 9 | 0.71 / 4.0 | 189 / 8820 / 0 | 5007 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 1001 of 1001 steps entirely, 1001 records, 0 deviations, 0 gaps; node 2: 1001 of 1001 steps entirely, 1001 records, 0 deviations, 0 gaps

**OK**
