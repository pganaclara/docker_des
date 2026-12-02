# 20261202-123214-emu-fms-loc-4

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 4 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 180 signed records checked
- step: **1952.6 ms** (sd 0.5, 1952.0 .. 1955.0); first row at 131.1; zero tests 1821.1; per event, records included, 1957.6 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.17 s here; ESP32-S3 estimate 65.2 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 192 | 0 | 0 |
| 1 | L11 L21 | 4 | 2 | 0 | 2 | 0.01 / 258.1 | 90 / 0 / 0 | 274 | 2 | 0 |
| 2 | L31 L33 L35 L37 L39 L41 | 17 | 6 | 0 | 6 | 0.01 / 774.0 | 270 / 0 / 0 | 451 | 0 | 0 |
| 3 | L51 L53 L61 L63 L65 | 10 | 5 | 0 | 5 | 0.01 / 644.6 | 225 / 0 / 0 | 405 | 0 | 0 |
| 4 | L71 L73 L81 | 6 | 3 | 0 | 3 | 0.01 / 386.8 | 135 / 0 / 0 | 320 | 3 | 0 |

**OK**
