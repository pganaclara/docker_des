# 20261202-103345-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **59.0 ms** (sd 8.2, 44.0 .. 78.2); first row at 4.4; zero tests 50.0; per event, records included, 67.2 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.48 s here; ESP32-S3 estimate 149.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 334 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 15.2 | 270 / 0 / 0 | 363 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 15.5 | 270 / 0 / 0 | 363 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 15.8 | 270 / 0 / 0 | 364 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 17.6 | 315 / 0 / 0 | 408 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 22.5 | 360 / 0 / 0 | 455 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 23.6 | 360 / 0 / 0 | 454 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 48.7 | 495 / 0 / 0 | 590 | 0 | 0 |

**OK**
