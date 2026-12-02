# 20261202-105103-plan-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- planner: 1000 steps; decisions **PASS** (11296 decisions checked over 1001 steps); 8008 signed records checked
- step: **20.0 ms** (sd 4.0, 13.8 .. 39.1); first row at 3.7; zero tests 15.7; per event, records included, 30.1 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.39 s here; ESP32-S3 estimate 98.8 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 8027 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.35 / 2.8 | 63 / 2940 / 0 | 3004 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.34 / 2.9 | 63 / 2940 / 0 | 3006 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 2.30 / 9.2 | 420 / 19600 / 0 | 7012 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.38 / 3.0 | 63 / 2940 / 0 | 3007 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.70 / 5.7 | 126 / 5880 / 0 | 4008 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 1.02 / 7.6 | 189 / 8820 / 0 | 5008 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 0.70 / 5.1 | 126 / 5880 / 0 | 4006 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 0.41 / 2.5 | 63 / 2940 / 0 | 3009 | 0 | 0 |

**OK**
