# 20261202-124031-emu-fms-loc-2

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 2 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 90 signed records checked
- step: **1955.0 ms** (sd 3.9, 1952.9 .. 1975.6); first row at 131.7; zero tests 1822.8; per event, records included, 1957.5 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.31 s here; ESP32-S3 estimate 86.6 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 97 | 0 | 0 |
| 1 | L11 L21 L31 L33 L35 L37 L39 L41 | 21 | 8 | 0 | 8 | 0.01 / 1033.3 | 360 / 0 / 0 | 453 | 0 | 0 |
| 2 | L51 L53 L61 L63 L65 L71 L73 L81 | 16 | 8 | 0 | 8 | 0.01 / 1033.9 | 360 / 0 / 0 | 453 | 0 | 0 |

**OK**
