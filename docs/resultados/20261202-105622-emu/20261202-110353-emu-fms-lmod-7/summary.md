# 20261202-110353-emu-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 52 rows; the plant and 7 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 315 signed records checked
- step: **6053.4 ms** (sd 1.5, 6051.1 .. 6058.4); first row at 133.3; zero tests 5918.5; per event, records included, 6061.7 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.48 s here; ESP32-S3 estimate 149.7 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 52 tested | — | 0 | — | — | 332 | 0 | 0 |
| 1 | S0 | 18 | 6 | 0 | 6 | 0.01 / 783.7 | 270 / 0 / 0 | 798 | 0 | 0 |
| 2 | S1 | 18 | 6 | 0 | 6 | 0.01 / 783.3 | 270 / 0 / 0 | 799 | 0 | 0 |
| 3 | S2 | 18 | 6 | 0 | 6 | 0.01 / 783.0 | 270 / 0 / 0 | 798 | 0 | 0 |
| 4 | S3 | 21 | 7 | 0 | 7 | 0.01 / 912.7 | 315 / 0 / 0 | 842 | 0 | 0 |
| 5 | S4 | 44 | 8 | 0 | 8 | 0.01 / 1072.1 | 360 / 0 / 0 | 802 | 0 | 0 |
| 6 | S5 | 44 | 8 | 0 | 8 | 0.01 / 1072.0 | 360 / 0 / 0 | 801 | 0 | 0 |
| 7 | S6 | 164 | 11 | 0 | 11 | 0.01 / 1618.0 | 495 / 0 / 0 | 938 | 0 | 0 |

**OK**
