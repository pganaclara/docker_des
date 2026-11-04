# 20261104-161208-loss5-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **2701.9 ms** (sd 833.6, 1482.2 .. 4970.0); candidates 622.3 | re-randomizing 65.3 | sums 442.3 | parts and zero tests 1608.7 (testing 41.5)
- emulation: none (this machine); 5 % of the frames dropped
- between events, this machine: 0.97 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2740 | 95 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 5.8 / 17.6 / 30.5 | 1305 | 64 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 6.1 / 18.1 / 30.8 | 1293 | 50 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 6.5 / 17.5 / 30.5 | 1296 | 53 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 7.1 / 16.3 / 30.5 | 1340 | 54 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 19.8 / 24.0 / 30.7 | 1798 | 81 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 19.3 / 24.2 / 31.3 | 1803 | 87 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 80.5 / 23.0 / 31.0 | 4314 | 193 | 0 |

**OK**
