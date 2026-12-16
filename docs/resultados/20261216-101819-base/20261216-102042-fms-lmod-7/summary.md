# 20261216-102042-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **73.1 ms** (sd 8.2, 54.8 .. 87.1); first row at 4.6; zero tests 177.6; per event, records included, 73.9 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.50 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 333 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 10.3 | 270 / 0 / 0 | 366 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 10.2 | 270 / 0 / 0 | 365 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 10.8 | 270 / 0 / 0 | 363 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 12.3 | 315 / 0 / 0 | 408 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 26.0 | 360 / 0 / 0 | 454 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 25.6 | 360 / 0 / 0 | 453 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 65.6 | 495 / 0 / 0 | 589 | 0 | 0 |

**OK**
