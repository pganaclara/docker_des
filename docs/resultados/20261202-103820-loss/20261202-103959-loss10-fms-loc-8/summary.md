# 20261202-103959-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1483.2 ms** (sd 1009.8, 16.2 .. 4403.4); first row at 4.1; zero tests 13.9; per event, records included, 2007.4 ms
- emulation: none (this machine); 10 % of the frames dropped
- boot of the supervisor nodes (initial state and stock): 0.57 s here; ESP32-S3 estimate 207.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 493 | 61 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.27 / 1.5 | 135 / 0 / 0 | 295 | 3 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.28 / 1.5 | 135 / 0 / 0 | 298 | 3 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 1.83 / 6.9 | 900 / 0 / 0 | 485 | 22 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.28 / 1.7 | 135 / 0 / 0 | 300 | 3 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.88 / 3.5 | 270 / 0 / 0 | 347 | 13 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 1.02 / 4.8 | 405 / 0 / 0 | 388 | 9 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 0.61 / 3.1 | 270 / 0 / 0 | 351 | 11 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 1.12 / 1.7 | 135 / 0 / 0 | 295 | 4 | 0 |

**OK**
