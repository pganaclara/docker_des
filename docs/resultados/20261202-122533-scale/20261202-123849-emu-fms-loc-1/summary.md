# 20261202-123849-emu-fms-loc-1

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 1 supervisor node(s); P-256; local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 45 signed records checked
- step: **2228.2 ms** (sd 6.2, 2223.4 .. 2249.9); first row at 131.2; zero tests 1824.5; per event, records included, 2229.5 ms
- emulation: ESP32-S3, 113.60 ms per multiplication, 0.00 ms per addition, frames paced 1000 us
- boot of the supervisor nodes (initial state and stock): 0.52 s here; ESP32-S3 estimate 172.0 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 49 | 0 | 0 |
| 1 | L11 L21 L31 L33 L35 L37 L39 L41 L51 L53 L61 L63 L65 L71 L73 L81 | 37 | 16 | 0 | 16 | 0.02 / 2068.7 | 720 / 0 / 0 | 812 | 0 | 0 |

**OK**
