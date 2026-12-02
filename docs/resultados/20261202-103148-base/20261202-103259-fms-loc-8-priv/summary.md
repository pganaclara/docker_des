# 20261202-103259-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **17.6 ms** (sd 3.5, 12.3 .. 27.8); first row at 3.6; zero tests 13.7; per event, records included, 26.5 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.51 s here; ESP32-S3 estimate 207.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 380 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.35 / 2.6 | 135 / 0 / 0 | 141 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.30 / 2.3 | 135 / 0 / 0 | 139 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 2.11 / 7.4 | 900 / 0 / 0 | 319 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.34 / 2.3 | 135 / 0 / 0 | 138 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.76 / 3.8 | 270 / 0 / 0 | 184 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 0.88 / 5.5 | 405 / 0 / 0 | 228 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 0.69 / 4.0 | 270 / 0 / 0 | 183 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 0.36 / 2.2 | 135 / 0 / 0 | 142 | 0 | 0 |

**OK**
