# 20261202-103237-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **16.4 ms** (sd 2.6, 12.2 .. 23.3); first row at 3.4; zero tests 12.6; per event, records included, 24.9 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.25 s here; ESP32-S3 estimate 54.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 386 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 1 | 0.01 / 1.9 | 45 / 0 / 0 | 142 | 1 | 0 |
| 2 | L21 | 2 | 1 | 0 | 1 | 0.01 / 2.0 | 45 / 0 / 0 | 142 | 1 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 5 | 0.01 / 8.3 | 225 / 0 / 0 | 325 | 5 | 0 |
| 4 | L41 | 2 | 1 | 0 | 1 | 0.01 / 2.0 | 45 / 0 / 0 | 142 | 1 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 2 | 0.01 / 3.8 | 90 / 0 / 0 | 186 | 2 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 3 | 0.01 / 5.6 | 135 / 0 / 0 | 232 | 3 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 2 | 0.01 / 3.8 | 90 / 0 / 0 | 183 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 1 | 0.01 / 2.5 | 45 / 0 / 0 | 140 | 1 | 0 |

**OK**
