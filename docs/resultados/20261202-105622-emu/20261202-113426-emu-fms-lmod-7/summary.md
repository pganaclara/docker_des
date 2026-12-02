# 20261202-113426-emu-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **6054.7 ms** (sd 1.3, 6051.9 .. 6058.2); first row at 133.5; zero tests 5919.3; per event, records included, 6063.7 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.49 s here; ESP32-S3 estimate 149.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 335 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 784.3 | 270 / 0 / 0 | 800 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 783.8 | 270 / 0 / 0 | 800 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 783.3 | 270 / 0 / 0 | 799 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 913.1 | 315 / 0 / 0 | 845 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 1072.6 | 360 / 0 / 0 | 802 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 1072.4 | 360 / 0 / 0 | 802 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 1618.7 | 495 / 0 / 0 | 938 | 0 | 0 |

**OK**
