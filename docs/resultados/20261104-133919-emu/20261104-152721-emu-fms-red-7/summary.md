# 20261104-152721-emu-fms-red-7

- problem `supervisor_data_fms.h`, family **LMOD_RED**, 7 factor(s), 37 states, 347 candidates, 15 rows (8 of several factors); the plant and 7 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 315 signed records checked
- step: **6246.0 ms** (sd 7.5, 6221.2 .. 6256.6); candidates 26.6 | re-randomizing 663.4 | sums 2624.9 | parts and zero tests 2939.1 (testing 2814.6)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.15 s; ESP32-S3 estimate: 33.5 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 37 | — | — | 37 Enc(0) | — | 1265 | 44 | 0 |
| 1 | S0_red | 2 | 23 | 2 | 24 | 0.0 / 240.0 / 1674.8 | 1165 | 0 | 0 |
| 2 | S1_red | 2 | 23 | 2 | 24 | 0.0 / 240.0 / 1674.2 | 1120 | 0 | 0 |
| 3 | S2_red | 3 | 27 | 3 | 28 | 35.1 / 497.7 / 1673.5 | 1125 | 0 | 0 |
| 4 | S3_red | 4 | 30 | 4 | 31 | 52.7 / 737.6 / 1673.0 | 1123 | 0 | 0 |
| 5 | S4_red | 6 | 49 | 6 | 49 | 157.9 / 1422.5 / 1672.7 | 1166 | 0 | 0 |
| 6 | S5_red | 7 | 61 | 8 | 61 | 351.1 / 1814.9 / 1672.1 | 1253 | 44 | 0 |
| 7 | S6_red | 13 | 134 | 11 | 137 | 613.7 / 1867.6 / 1671.7 | 1565 | 0 | 0 |

**OK**
