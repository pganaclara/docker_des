| scenario | runs | family | nodes | states | rows | steps | step (ms) | ±IC95 | sd | min .. max | zero tests | per event (ms) | boot (s) | decisions | resent |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ct2-loc-pl-4 | 3 | LOC | 4 | 34 | 23 | 200 | **9.9** | 0.7 | 0.7 | 8.9 .. 13.0 | 19.3 | 10.0 | 2.38 | PASS 8442 | 42 |
| ct3-loc-pl-6 | 3 | LOC | 6 | 624 | 35 | 200 | **19.0** | 4.2 | 8.2 | 13.1 .. 63.6 | 42.2 | 19.4 | 3.11 | PASS 13266 | 15 |
| ct4-loc-pl-8 | 3 | LOC | 8 | 11557 | 47 | 200 | **146.2** | 17.4 | 17.7 | 118.6 .. 208.4 | 50.1 | 146.5 | 5.93 | PASS 18090 | 1 |
| ct5-loc-pl-10 | 3 | LOC | 10 | 152990 | 59 | 100 | **1582.0** | 123.8 | 93.1 | 1286.2 .. 2003.9 | 60.5 | 1582.4 | 33.64 | PASS 11514 | 650 |
| fms-loc-pl-8 | 3 | LOC | 8 | 562 | 70 | 200 | **47.7** | 1.3 | 17.3 | 28.7 .. 94.4 | 116.2 | 48.2 | 8.08 | PASS 18693 | 41 |

Timers (plant and controllers in the same container): an uncontrollable event so many ms after the step that made it possible; late = the supervisors were still on an earlier event.

| scenario | timer (ms) | uncontrollable fired | late | max late (ms) |
|---|---|---|---|---|
| ct2-loc-pl-4 | 200 | 300 | 0 | 2 |
| ct3-loc-pl-6 | 200 | 297 | 8 | 7 |
| ct4-loc-pl-8 | 500 | 297 | 91 | 112 |
| ct5-loc-pl-10 | 5000 | 148 | 47 | 644 |
| fms-loc-pl-8 | 200 | 285 | 73 | 69 |
