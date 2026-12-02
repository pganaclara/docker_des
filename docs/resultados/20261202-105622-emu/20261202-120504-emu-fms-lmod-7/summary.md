# 20261202-120504-emu-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **6054.7 ms** (sd 2.6, 6051.3 .. 6067.4); first row at 133.5; zero tests 5919.6; per event, records included, 6063.7 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.62 s here; ESP32-S3 estimate 149.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 336 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.02 / 784.3 | 270 / 0 / 0 | 807 | 6 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 783.8 | 270 / 0 / 0 | 806 | 6 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 783.8 | 270 / 0 / 0 | 808 | 6 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 913.5 | 315 / 0 / 0 | 852 | 7 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 1073.0 | 360 / 0 / 0 | 812 | 8 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 1072.7 | 360 / 0 / 0 | 800 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 1619.0 | 495 / 0 / 0 | 938 | 0 | 0 |

**OK**
