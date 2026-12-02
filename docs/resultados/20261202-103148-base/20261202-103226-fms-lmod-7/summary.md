# 20261202-103226-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **61.2 ms** (sd 8.7, 43.7 .. 78.9); first row at 4.2; zero tests 51.4; per event, records included, 69.7 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.50 s here; ESP32-S3 estimate 149.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 339 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 16.2 | 270 / 0 / 0 | 371 | 6 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 17.1 | 270 / 0 / 0 | 373 | 6 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 16.5 | 270 / 0 / 0 | 363 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 17.8 | 315 / 0 / 0 | 409 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 25.2 | 360 / 0 / 0 | 464 | 8 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 26.4 | 360 / 0 / 0 | 463 | 8 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 51.6 | 495 / 0 / 0 | 603 | 11 | 0 |

**OK**
