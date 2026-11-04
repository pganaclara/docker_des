# 20261104-150243-emu-fms-lmod-6

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 6 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 270 signed records checked
- step: **15924.8 ms** (sd 9.7, 15899.8 .. 15947.9); candidates 99.0 | re-randomizing 5864.4 | sums 6781.3 | parts and zero tests 2798.0 (testing 2674.9)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.73 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2980 | 37 | 0 |
| 1 | S0 S1 | 36 | 116 | 7 | 118 | 1053.1 / 1411.0 / 1673.9 | 1825 | 0 | 0 |
| 2 | S2 | 18 | 54 | 6 | 55 | 508.6 / 1217.9 / 1673.2 | 1648 | 0 | 0 |
| 3 | S3 | 21 | 63 | 6 | 64 | 561.3 / 1217.7 / 1672.9 | 1648 | 0 | 0 |
| 4 | S4 | 44 | 165 | 8 | 165 | 1720.0 / 1920.2 / 1672.4 | 1997 | 44 | 0 |
| 5 | S5 | 44 | 165 | 8 | 165 | 1719.6 / 1920.2 / 1672.2 | 1957 | 10 | 0 |
| 6 | S6 | 164 | 717 | 11 | 720 | 7560.0 / 1972.9 / 1671.6 | 4025 | 0 | 0 |

**OK**
