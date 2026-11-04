# 20261104-143852-emu-fms-lmod-4

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 4 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 180 signed records checked
- step: **15565.1 ms** (sd 7.8, 15541.4 .. 15581.2); candidates 97.3 | re-randomizing 5868.3 | sums 7016.2 | parts and zero tests 2524.8 (testing 2405.0)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.67 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2577 | 0 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 1053.2 / 1410.7 / 1674.4 | 1825 | 44 | 0 |
| 2 | S2 S3 | 39 | 117 | 7 | 119 | 1071.0 / 1411.0 / 1673.7 | 1741 | 4 | 0 |
| 3 | S4 S5 | 88 | 330 | 8 | 330 | 3440.6 / 2201.1 / 1673.2 | 2485 | 0 | 0 |
| 4 | S6 | 164 | 717 | 11 | 720 | 7561.6 / 1972.8 / 1672.7 | 4028 | 0 | 0 |

**OK**
