# 20261202-125323-emu-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1952.9 ms** (sd 0.4, 1952.3 .. 1954.2); first row at 131.2; zero tests 1821.0; per event, records included, 1963.8 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.24 s here; ESP32-S3 estimate 54.5 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 384 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 1 | 0.01 / 129.2 | 45 / 0 / 0 | 227 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 1 | 0.01 / 129.1 | 45 / 0 / 0 | 226 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 5 | 0.01 / 644.6 | 225 / 0 / 0 | 406 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 1 | 0.01 / 129.0 | 45 / 0 / 0 | 228 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 2 | 0.01 / 257.8 | 90 / 0 / 0 | 271 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 3 | 0.01 / 386.6 | 135 / 0 / 0 | 316 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 2 | 0.01 / 257.6 | 90 / 0 / 0 | 272 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 1 | 0.01 / 128.9 | 45 / 0 / 0 | 230 | 0 | 0 |

**OK**
