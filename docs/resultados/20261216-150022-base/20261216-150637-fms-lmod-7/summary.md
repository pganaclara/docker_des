# 20261216-150637-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **54.5 ms** (sd 4.7, 43.3 .. 68.8); first row at 4.2; zero tests 106.6; per event, records included, 55.1 ms
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 1.11 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 332 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 8.2 | 270 / 0 / 0 | 362 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 8.3 | 270 / 0 / 0 | 363 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 8.6 | 270 / 0 / 0 | 362 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 9.3 | 315 / 0 / 0 | 407 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 19.0 | 360 / 0 / 0 | 451 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 19.5 | 360 / 0 / 0 | 451 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 50.5 | 495 / 0 / 0 | 589 | 0 | 0 |

**OK**
