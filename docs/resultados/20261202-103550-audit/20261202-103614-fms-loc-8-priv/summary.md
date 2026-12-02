# 20261202-103614-fms-loc-8-priv

- problem `supervisor_data_fms.h`, family **LOC**, 16 factor(s), 37 states, 16 rows; the plant and 8 supervisor node(s); P-256; re-randomized, constant work, local events
- trace of the header: 44 steps; decisions **PASS** (559 decisions checked over 45 steps); 360 signed records checked
- step: **20.2 ms** (sd 3.0, 14.6 .. 25.0); first row at 4.0; zero tests 15.8; per event, records included, 30.2 ms
- emulation: none (this machine)
- boot of the supervisor nodes (initial state and stock): 0.68 s here; ESP32-S3 estimate 207.9 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 16 tested | — | 0 | — | — | 381 | 0 | 0 |
| 1 | L11 | 2 | 1 | 0 | 3 | 0.66 / 2.7 | 135 / 0 / 0 | 139 | 0 | 0 |
| 2 | L21 | 2 | 1 | 0 | 3 | 0.68 / 2.3 | 135 / 0 / 0 | 139 | 0 | 0 |
| 3 | L31 L33 L35 L37 L39 | 15 | 5 | 0 | 20 | 2.15 / 8.7 | 900 / 0 / 0 | 320 | 0 | 0 |
| 4 | L41 | 2 | 1 | 0 | 3 | 0.33 / 2.3 | 135 / 0 / 0 | 138 | 0 | 0 |
| 5 | L51 L53 | 4 | 2 | 0 | 6 | 0.86 / 4.3 | 270 / 0 / 0 | 182 | 0 | 0 |
| 6 | L61 L63 L65 | 6 | 3 | 0 | 9 | 1.20 / 5.8 | 405 / 0 / 0 | 227 | 0 | 0 |
| 7 | L71 L73 | 4 | 2 | 0 | 6 | 0.80 / 4.1 | 270 / 0 / 0 | 181 | 0 | 0 |
| 8 | L81 | 2 | 1 | 0 | 3 | 0.63 / 2.3 | 135 / 0 / 0 | 140 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 8: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
