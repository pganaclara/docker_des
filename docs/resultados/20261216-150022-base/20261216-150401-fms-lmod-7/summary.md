# 20261216-150401-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **67.7 ms** (sd 9.2, 53.5 .. 88.3); first row at 4.6; zero tests 161.7; per event, records included, 68.5 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.23 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 335 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 9.7 | 270 / 0 / 0 | 363 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 9.6 | 270 / 0 / 0 | 363 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 10.7 | 270 / 0 / 0 | 365 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 10.1 | 315 / 0 / 0 | 409 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 22.9 | 360 / 0 / 0 | 454 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 22.4 | 360 / 0 / 0 | 453 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 60.8 | 495 / 0 / 0 | 590 | 0 | 0 |

**OK**
