# 20261202-104314-loss10-fms-loc-8

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **1090.2 ms** (sd 859.2, 16.7 .. 4045.5); first row at 3.7; zero tests 14.0; per event, records included, 1411.4 ms
- emulation: none (this machine); 10 % of the frames dropped
- boot of the supervisor nodes (initial state and stock): 0.61 s here; ESP32-S3 estimate 207.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 513 | 52 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.28 / 1.4 | 135 / 0 / 0 | 264 | 5 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.28 / 1.6 | 135 / 0 / 0 | 260 | 4 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 2.16 / 7.6 | 900 / 0 / 0 | 473 | 41 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.49 / 2.0 | 135 / 0 / 0 | 267 | 6 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.80 / 3.7 | 270 / 0 / 0 | 313 | 13 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 0.97 / 4.3 | 405 / 0 / 0 | 365 | 19 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 0.86 / 3.0 | 270 / 0 / 0 | 309 | 11 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 0.85 / 1.9 | 135 / 0 / 0 | 266 | 7 | 0 |

**OK**
