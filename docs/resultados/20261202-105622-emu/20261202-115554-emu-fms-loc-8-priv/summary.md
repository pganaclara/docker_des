# 20261202-115554-emu-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1988.0 ms** (sd 0.5, 1987.3 .. 1989.6); first row at 166.8; zero tests 1820.7; per event, records included, 1997.8 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.64 s here; ESP32-S3 estimate 207.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 385 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 35.76 / 129.1 | 135 / 0 / 0 | 228 | 1 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 35.67 / 129.0 | 135 / 0 / 0 | 225 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 267.88 / 644.1 | 900 / 0 / 0 | 407 | 1 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 35.72 / 128.9 | 135 / 0 / 0 | 228 | 1 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 71.38 / 258.1 | 270 / 0 / 0 | 275 | 2 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 107.26 / 386.5 | 405 / 0 / 0 | 316 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 71.40 / 258.0 | 270 / 0 / 0 | 276 | 2 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 35.71 / 128.9 | 135 / 0 / 0 | 229 | 1 | 0 |

**OK**
