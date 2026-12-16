# 20261216-145118-fms-loc-pl-8

- problem `supervisor_data_fms.h`, family **LOC**, 24 factor(s), 562 states, 70 rows; the plant and 8 supervisor node(s); P-256; local events
- planner: 200 steps; decisions **PASS** (6231 decisions checked over 201 steps); 1608 signed records checked
- step: **75.8 ms** (sd 18.3, 40.8 .. 110.3); first row at 4.4; zero tests 211.4; per event, records included, 77.0 ms
- plant and controllers in the same container, encrypted; timers: an uncontrollable event 200 ms after the step that made it possible; 95 fired, 13 late (mean 1.3, max 15 ms); 2.7 s waiting, 18.1 s in all
- frames dropped: none
- boot of the supervisor nodes (initial state and stock): 10.83 s

| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 (plant) | — | — | 70 tested | — | 0 | — | — | 1629 | 0 | 0 |
| 1 | LC10 C1 | 4 | 3 | 0 | 3 | 0.01 / 2.2 | 603 / 0 / 0 | 1026 | 0 | 0 |
| 2 | LC22 C2 | 4 | 3 | 0 | 3 | 0.01 / 2.2 | 603 / 0 / 0 | 1025 | 0 | 0 |
| 3 | LRobot1 LRobot3 LRobot5 LRobot7 LRobot8 LRobot10 LRobot12 Robot | 60 | 32 | 0 | 32 | 0.02 / 32.8 | 6432 / 0 / 0 | 6837 | 0 | 0 |
| 4 | LMill4 Mill | 5 | 3 | 0 | 3 | 0.01 / 3.0 | 603 / 0 / 0 | 1024 | 0 | 0 |
| 5 | LLathe6 Lathe | 6 | 6 | 0 | 6 | 0.01 / 6.5 | 1206 / 0 / 0 | 1625 | 0 | 0 |
| 6 | LAM9 LAM11 LAM13 AM | 194 | 14 | 0 | 14 | 0.02 / 34.8 | 2814 / 0 / 0 | 3227 | 0 | 0 |
| 7 | LC314 C3 | 127 | 6 | 0 | 6 | 0.01 / 13.9 | 1206 / 0 / 0 | 1623 | 0 | 0 |
| 8 | LPD15 PD | 162 | 3 | 0 | 3 | 0.02 / 8.9 | 603 / 0 / 0 | 1025 | 0 | 0 |

**OK**
