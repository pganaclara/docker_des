# 20261228-133830-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **46.1 ms** (sd 3.7, 39.5 .. 56.5); first row at 3.2; zero tests 75.3; per event, records included, 46.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 0.95 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 338 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 6.9 | 270 / 0 / 0 | 370 | 6 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 6.5 | 270 / 0 / 0 | 371 | 6 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 6.8 | 270 / 0 / 0 | 365 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 7.6 | 315 / 0 / 0 | 416 | 7 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 16.0 | 360 / 0 / 0 | 462 | 8 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 15.8 | 360 / 0 / 0 | 462 | 8 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 43.1 | 495 / 0 / 0 | 602 | 11 | 0 |

**OK**
