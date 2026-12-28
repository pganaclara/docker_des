# 20261228-141148-fms-loc-pl-8

- problem `supervisor_data_fms.h`, family **LOC**, 24 factor(s), 562 states, 70 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6231 decisions checked over 201 steps); 1608 signed records checked
- step: **47.4 ms** (sd 17.4, 29.2 .. 91.1); first row at 3.0; zero tests 110.7; per event, records included, 47.8 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 95 fired, 24 late (mean 2.3, max 22 ms); 3.0 s waiting, 12.5 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 7.70 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 70 tested | — | 0 | — | — | 1630 | 0 | 0 |
| 1 | LC10 C1 | 4 | 3 | 0 | 3 | 0.01 / 1.4 | 603 / 0 / 0 | 1021 | 0 | 0 |
| 2 | LC22 C2 | 4 | 3 | 0 | 3 | 0.01 / 1.5 | 603 / 0 / 0 | 1019 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 Robot | 60 | 32 | 0 | 32 | 0.01 / 24.0 | 6432 / 0 / 0 | 6872 | 32 | 0 |
| 4 | LMill4 Mill | 5 | 3 | 0 | 3 | 0.01 / 1.8 | 603 / 0 / 0 | 1020 | 0 | 0 |
| 5 | LLathe6 Lathe | 6 | 6 | 0 | 6 | 0.01 / 4.5 | 1206 / 0 / 0 | 1623 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 AM | 194 | 14 | 0 | 14 | 0.01 / 24.3 | 2814 / 0 / 0 | 3226 | 0 | 0 |
| 7 | LC314 C3 | 127 | 6 | 0 | 6 | 0.01 / 9.6 | 1206 / 0 / 0 | 1628 | 6 | 0 |
| 8 | LPD15 PD | 162 | 3 | 0 | 3 | 0.01 / 6.2 | 603 / 0 / 0 | 1024 | 3 | 0 |

**OK**
