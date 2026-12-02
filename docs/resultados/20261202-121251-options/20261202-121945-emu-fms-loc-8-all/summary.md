# 20261202-121945-emu-fms-loc-8-all

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; no option
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1952.4 ms** (sd 0.3, 1952.0 .. 1954.0); first row at 131.1; zero tests 1820.7; per event, records included, 1961.8 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.20 s here; ESP32-S3 estimate 54.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 379 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 1 | 0.01 / 129.1 | 45 / 0 / 0 | 224 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 1 | 0.01 / 128.9 | 45 / 0 / 0 | 228 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 5 | 0.01 / 644.3 | 225 / 0 / 0 | 407 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 1 | 0.01 / 128.9 | 45 / 0 / 0 | 226 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 2 | 0.01 / 257.7 | 90 / 0 / 0 | 272 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 3 | 0.01 / 386.4 | 135 / 0 / 0 | 316 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 2 | 0.01 / 257.6 | 90 / 0 / 0 | 270 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 1 | 0.01 / 128.9 | 45 / 0 / 0 | 229 | 0 | 0 |

**OK**
