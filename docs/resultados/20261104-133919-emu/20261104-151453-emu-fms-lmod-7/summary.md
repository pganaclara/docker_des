# 20261104-151453-emu-fms-lmod-7

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **16253.8 ms** (sd 30.5, 16218.5 .. 16437.5); candidates 100.0 | re-randomizing 5865.3 | sums 6877.6 | parts and zero tests 2937.4 (testing 2813.0)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.72 s; ESP32-S3 estimate: 176.3 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 3159 | 86 | 0 |
| 1 | S0 | 18 | 58 | 6 | 59 | 526.2 / 1217.9 / 1674.3 | 1648 | 0 | 0 |
| 2 | S1 | 18 | 58 | 6 | 59 | 526.3 / 1218.1 / 1673.6 | 1633 | 1 | 0 |
| 3 | S2 | 18 | 54 | 6 | 55 | 509.1 / 1218.0 / 1673.1 | 1607 | 1 | 0 |
| 4 | S3 | 21 | 63 | 6 | 64 | 561.6 / 1217.9 / 1672.4 | 1653 | 1 | 0 |
| 5 | S4 | 44 | 165 | 8 | 165 | 1719.1 / 1920.8 / 1672.0 | 2047 | 45 | 0 |
| 6 | S5 | 44 | 165 | 8 | 165 | 1719.1 / 1920.6 / 1671.5 | 1960 | 1 | 0 |
| 7 | S6 | 164 | 717 | 11 | 720 | 7570.8 / 1973.3 / 1671.4 | 4026 | 0 | 0 |

**OK**
