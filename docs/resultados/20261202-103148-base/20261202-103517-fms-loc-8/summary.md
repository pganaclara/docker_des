# 20261202-103517-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **19.7 ms** (sd 4.0, 14.0 .. 30.0); first row at 3.7; zero tests 15.8; per event, records included, 29.7 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.32 s here; ESP32-S3 estimate 54.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 1 | 0.01 / 2.0 | 45 / 0 / 0 | 139 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 1 | 0.01 / 1.8 | 45 / 0 / 0 | 139 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 5 | 0.01 / 9.2 | 225 / 0 / 0 | 318 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 1 | 0.01 / 2.8 | 45 / 0 / 0 | 137 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 2 | 0.01 / 4.0 | 90 / 0 / 0 | 182 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 3 | 0.01 / 6.0 | 135 / 0 / 0 | 228 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 2 | 0.01 / 4.1 | 90 / 0 / 0 | 181 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 1 | 0.01 / 2.6 | 45 / 0 / 0 | 141 | 0 | 0 |

**OK**
