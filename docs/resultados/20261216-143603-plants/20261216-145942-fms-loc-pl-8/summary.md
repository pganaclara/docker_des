# 20261216-145942-fms-loc-pl-8

- problem `supervisor_data_fms.h`, family **LOC**, 24 factor(s), 562 states, 70 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6231 decisions checked over 201 steps); 1608 signed records checked
- step: **79.8 ms** (sd 21.6, 41.9 .. 150.7); first row at 4.6; zero tests 228.1; per event, records included, 81.8 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 95 fired, 21 late (mean 5.3, max 67 ms); 2.5 s waiting, 18.9 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 9.30 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 70 tested | — | 0 | — | — | 1631 | 0 | 0 |
| 1 | LC10 C1 | 4 | 3 | 0 | 3 | 0.01 / 2.0 | 603 / 0 / 0 | 1025 | 0 | 0 |
| 2 | LC22 C2 | 4 | 3 | 0 | 3 | 0.01 / 2.1 | 603 / 0 / 0 | 1022 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 Robot | 60 | 32 | 0 | 32 | 0.02 / 32.2 | 6432 / 0 / 0 | 6836 | 0 | 0 |
| 4 | LMill4 Mill | 5 | 3 | 0 | 3 | 0.01 / 2.9 | 603 / 0 / 0 | 1024 | 0 | 0 |
| 5 | LLathe6 Lathe | 6 | 6 | 0 | 6 | 0.01 / 6.3 | 1206 / 0 / 0 | 1622 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 AM | 194 | 14 | 0 | 14 | 0.02 / 34.4 | 2814 / 0 / 0 | 3226 | 0 | 0 |
| 7 | LC314 C3 | 127 | 6 | 0 | 6 | 0.03 / 13.6 | 1206 / 0 / 0 | 1625 | 0 | 0 |
| 8 | LPD15 PD | 162 | 3 | 0 | 3 | 0.02 / 9.4 | 603 / 0 / 0 | 1024 | 0 | 0 |

**OK**
