# 20261104-145042-emu-fms-lmod-5

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 5 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 225 signed records checked
- step: **15785.0 ms** (sd 6.7, 15769.2 .. 15799.3); candidates 98.6 | re-randomizing 5865.3 | sums 7011.2 | parts and zero tests 2662.5 (testing 2541.2)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.67 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2841 | 44 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 1052.8 / 1410.8 / 1674.6 | 1883 | 44 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 508.6 / 1217.6 / 1673.9 | 1648 | 0 | 0 |
| 3 | S3 S4 | 65 | 228 | 9 | 229 | 2281.9 / 2113.3 / 1673.3 | 2091 | 0 | 0 |
| 4 | S5 | 44 | 165 | 8 | 165 | 1720.1 / 1920.5 / 1672.8 | 1971 | 44 | 0 |
| 5 | S6 | 164 | 717 | 11 | 720 | 7558.7 / 1972.7 / 1672.3 | 4026 | 0 | 0 |

**OK**
