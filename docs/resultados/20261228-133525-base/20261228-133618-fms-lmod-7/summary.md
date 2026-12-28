# 20261228-133618-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **45.2 ms** (sd 3.8, 39.0 .. 61.1); first row at 3.4; zero tests 77.7; per event, records included, 45.6 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.09 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 333 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 6.4 | 270 / 0 / 0 | 364 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 6.8 | 270 / 0 / 0 | 364 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 7.4 | 270 / 0 / 0 | 362 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 7.8 | 315 / 0 / 0 | 408 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 15.6 | 360 / 0 / 0 | 453 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 15.3 | 360 / 0 / 0 | 453 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 41.9 | 495 / 0 / 0 | 589 | 0 | 0 |

**OK**
