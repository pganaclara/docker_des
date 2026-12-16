# 20261216-101900-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **64.5 ms** (sd 8.4, 50.3 .. 81.4); first row at 4.7; zero tests 153.7; per event, records included, 65.2 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.33 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 334 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 8.9 | 270 / 0 / 0 | 364 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 9.7 | 270 / 0 / 0 | 363 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 8.8 | 270 / 0 / 0 | 365 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 11.0 | 315 / 0 / 0 | 409 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 22.3 | 360 / 0 / 0 | 452 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 21.1 | 360 / 0 / 0 | 453 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 58.9 | 495 / 0 / 0 | 589 | 0 | 0 |

**OK**
