# 20261202-103356-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **16.7 ms** (sd 2.7, 13.9 .. 24.6); first row at 3.5; zero tests 13.0; per event, records included, 25.3 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.23 s here; ESP32-S3 estimate 54.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 1 | 0.01 / 1.9 | 45 / 0 / 0 | 137 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 1 | 0.01 / 2.2 | 45 / 0 / 0 | 137 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 5 | 0.01 / 7.3 | 225 / 0 / 0 | 318 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 1 | 0.01 / 2.1 | 45 / 0 / 0 | 138 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 2 | 0.01 / 3.6 | 90 / 0 / 0 | 183 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 3 | 0.01 / 4.7 | 135 / 0 / 0 | 227 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 2 | 0.01 / 3.6 | 90 / 0 / 0 | 183 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 1 | 0.01 / 1.9 | 45 / 0 / 0 | 139 | 0 | 0 |

**OK**
