# 20261104-135741-emu-fms-lmod-1

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 1 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 45 signed records checked
- step: **19531.3 ms** (sd 64.7, 19243.8 .. 19679.4); candidates 146.4 | re-randomizing 6116.6 | sums 11098.3 | parts and zero tests 2107.8 (testing 1991.7)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 1.00 s; ESP32-S3 estimate: 315.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2074 | 0 | 0 |
| 1 | S0 S1 S2 S3 S4 S5 S6 | 327 | 1280 | 15 | 1287 | 13407.7 / 3305.3 / 1674.7 | 6488 | 0 | 0 |

**OK**
