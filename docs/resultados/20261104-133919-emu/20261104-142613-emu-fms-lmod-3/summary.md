# 20261104-142613-emu-fms-lmod-3

- problem `supervisor_data_fms.h`, family **LMOD**, 7 factor(s), 327 states, 1280 candidates, 15 rows (8 of several factors); the plant and 3 supervisor node(s); P-256
- trace of the header: 44 steps; decisions **PASS** (45 checked); 135 signed records checked
- step: **16736.7 ms** (sd 26.2, 16713.4 .. 16897.2); candidates 109.9 | re-randomizing 5913.2 | sums 8272.2 | parts and zero tests 2386.5 (testing 2268.2)
- emulation: ESP32-S3, 113.60 ms per multiplication, 8.85 ms per addition, frames paced 1000 us
- between events, this machine: 0.75 s; ESP32-S3 estimate: 216.7 s

| node | holds | cells | candidates | rows | prepared per event | step: sum / rows / parts (ms) | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | 327 | — | — | 327 Enc(0) | — | 2436 | 1 | 0 |
| 1 | S0 S1 S2 | 54 | 170 | 8 | 173 | 1562.7 / 1619.0 / 1674.7 | 2002 | 0 | 0 |
| 2 | S3 S4 | 65 | 228 | 9 | 229 | 2331.3 / 2113.3 / 1674.1 | 2177 | 0 | 0 |
| 3 | S5 S6 | 208 | 882 | 11 | 885 | 9333.1 / 2255.2 / 1673.4 | 4774 | 0 | 0 |

**OK**
