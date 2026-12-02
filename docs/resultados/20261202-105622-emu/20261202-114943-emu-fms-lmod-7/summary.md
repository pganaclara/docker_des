# 20261202-114943-emu-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **6054.5 ms** (sd 3.1, 6050.7 .. 6072.2); first row at 133.4; zero tests 5919.4; per event, records included, 6063.2 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.63 s here; ESP32-S3 estimate 149.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 338 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.02 / 783.9 | 270 / 0 / 0 | 799 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 783.8 | 270 / 0 / 0 | 809 | 6 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 783.7 | 270 / 0 / 0 | 801 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 913.4 | 315 / 0 / 0 | 854 | 7 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 1072.3 | 360 / 0 / 0 | 812 | 8 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 1073.1 | 360 / 0 / 0 | 813 | 8 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 1621.2 | 495 / 0 / 0 | 952 | 11 | 0 |

**OK**
