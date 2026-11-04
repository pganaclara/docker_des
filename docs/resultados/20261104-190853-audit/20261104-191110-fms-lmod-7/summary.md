# 20261104-191110-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **259.5 ms** (sd 47.2, 225.0 .. 488.1); candidates 33.1 | re-randomizing 82.8 | sums 77.8 | parts and zero tests 68.1 (testing 59.2)
- emulation: none (this machine)
- between events, this machine: 1.15 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2231 | 0 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 6.8 / 22.2 / 36.4 | 1106 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 7.5 / 23.1 / 36.5 | 1108 | 0 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 7.9 / 22.4 / 36.4 | 1105 | 0 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 9.1 / 21.2 / 38.1 | 1144 | 0 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 25.8 / 33.9 / 38.0 | 1563 | 0 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 24.5 / 33.1 / 37.4 | 1568 | 0 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 96.3 / 27.9 / 37.7 | 4027 | 0 | 0 |

- audit (des_audit, from each node's seed and the plant's transcript): node 1: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 2: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 3: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 4: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 5: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 6: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps; node 7: 45 of 45 steps entirely, 45 records, 0 deviations, 0 gaps

**OK**
