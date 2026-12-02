# 20261202-122336-emu-fms-loc-8-chg

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; changed rows, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **311.5 ms** (sd 92.7, 9.5 .. 474.8); first row at 127.5; zero tests 181.1; per event, records included, 321.0 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.17 s here; ESP32-S3 estimate 54.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 382 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 1 | 0.01 / 17.6 | 45 / 0 / 0 | 99 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 1 | 0.01 / 17.6 | 45 / 0 / 0 | 100 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 5 | 0.01 / 93.9 | 225 / 0 / 0 | 128 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 1 | 0.01 / 11.8 | 45 / 0 / 0 | 100 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 2 | 0.01 / 23.7 | 90 / 0 / 0 | 104 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 3 | 0.01 / 23.6 | 135 / 0 / 0 | 104 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 2 | 0.01 / 11.9 | 90 / 0 / 0 | 98 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 1 | 0.01 / 5.9 | 45 / 0 / 0 | 97 | 0 | 0 |

**OK**
