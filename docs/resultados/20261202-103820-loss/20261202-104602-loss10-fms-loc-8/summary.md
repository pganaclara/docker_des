# 20261202-104602-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1502.3 ms** (sd 975.4, 15.9 .. 4068.8); first row at 4.0; zero tests 13.9; per event, records included, 1715.9 ms
- emulation: none (this machine); 10 % of the frames dropped
- boot of the supervisor nodes (initial state and stock): 0.49 s here; ESP32-S3 estimate 207.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 527 | 77 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.34 / 1.6 | 135 / 0 / 0 | 297 | 9 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.27 / 1.6 | 135 / 0 / 0 | 295 | 7 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 1.74 / 7.1 | 900 / 0 / 0 | 472 | 27 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.35 / 1.8 | 135 / 0 / 0 | 285 | 5 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.74 / 3.1 | 270 / 0 / 0 | 341 | 14 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 1.10 / 4.7 | 405 / 0 / 0 | 386 | 20 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 1.17 / 3.0 | 270 / 0 / 0 | 333 | 12 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 0.54 / 2.0 | 135 / 0 / 0 | 291 | 11 | 0 |

**OK**
