# 20261104-141238-emu-fms-lmod-2

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 2 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 90 signed records checked
- step: **17877.3 ms** (sd 33.2, 17772.6 .. 17942.7); candidates 136.5 | re-randomizing 5975.8 | sums 9567.9 | parts and zero tests 2248.5 (testing 2131.9)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.87 s; ESP32-S3 estimate: 257.1 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2255 | 0 | 0 |
| 1 | S0 S1 S2 S3 | 75 | 233 | 9 | 237 | 2161.4 / 1830.4 / 1676.1 | 2353 | 0 | 0 |
| 2 | S4 S5 S6 | 252 | 1047 | 11 | 1050 | 11125.6 / 2534.8 / 1675.1 | 5477 | 0 | 0 |

**OK**
