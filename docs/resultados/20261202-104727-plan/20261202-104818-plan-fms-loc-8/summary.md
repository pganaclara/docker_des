# 20261202-104818-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **20.5 ms** (sd 4.3, 11.7 .. 36.4); first row at 3.7; zero tests 16.0; per event, records included, 30.7 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.25 s here; ESP32-S3 estimate 98.8 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 8029 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.37 / 3.0 | 63 / 2940 / 0 | 3005 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.32 / 3.0 | 63 / 2940 / 0 | 3005 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 2.41 / 9.2 | 420 / 19600 / 0 | 7010 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.38 / 3.0 | 63 / 2940 / 0 | 3006 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.70 / 5.7 | 126 / 5880 / 0 | 4007 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 1.02 / 7.8 | 189 / 8820 / 0 | 5009 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 0.70 / 5.3 | 126 / 5880 / 0 | 4006 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 0.43 / 2.5 | 63 / 2940 / 0 | 3007 | 0 | 0 |

**OK**
