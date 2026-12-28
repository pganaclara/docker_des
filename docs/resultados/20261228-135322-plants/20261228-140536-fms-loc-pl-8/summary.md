# 20261228-140536-fms-loc-pl-8

- problem `supervisor_data_fms.h`, family **LOC**, 24 factor(s), 562 states, 70 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6231 decisions checked over 201 steps); 1608 signed records checked
- step: **48.3 ms** (sd 16.8, 29.9 .. 94.4); first row at 3.2; zero tests 122.1; per event, records included, 49.1 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 95 fired, 23 late (mean 5.4, max 69 ms); 2.8 s waiting, 12.6 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 9.12 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 70 tested | — | 0 | — | — | 1629 | 0 | 0 |
| 1 | LC10 C1 | 4 | 3 | 0 | 3 | 0.01 / 1.5 | 603 / 0 / 0 | 1020 | 0 | 0 |
| 2 | LC22 C2 | 4 | 3 | 0 | 3 | 0.01 / 1.6 | 603 / 0 / 0 | 1023 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 Robot | 60 | 32 | 0 | 32 | 0.01 / 24.5 | 6432 / 0 / 0 | 6839 | 0 | 0 |
| 4 | LMill4 Mill | 5 | 3 | 0 | 3 | 0.01 / 2.0 | 603 / 0 / 0 | 1020 | 0 | 0 |
| 5 | LLathe6 Lathe | 6 | 6 | 0 | 6 | 0.01 / 4.6 | 1206 / 0 / 0 | 1623 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 AM | 194 | 14 | 0 | 14 | 0.01 / 24.9 | 2814 / 0 / 0 | 3228 | 0 | 0 |
| 7 | LC314 C3 | 127 | 6 | 0 | 6 | 0.01 / 9.9 | 1206 / 0 / 0 | 1622 | 0 | 0 |
| 8 | LPD15 PD | 162 | 3 | 0 | 3 | 0.01 / 6.4 | 603 / 0 / 0 | 1019 | 0 | 0 |

**OK**
