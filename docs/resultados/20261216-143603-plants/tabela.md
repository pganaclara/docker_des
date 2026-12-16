| scenario | runs | family | nodes | states | rows | steps | step (ms) | ±IC95 | sd | min .. max | zero tests | per event (ms) | boot (s) | decisions | resent |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ct2-loc-pl-4 | 3 | LOC | 4 | 34 | 23 | 200 | **16.4** | 0.8 | 6.0 | 8.8 .. 64.3 | 32.1 | 16.7 | 2.98 | PASS 8442 | 42 |
| ct3-loc-pl-6 | 3 | LOC | 6 | 624 | 35 | 200 | **31.4** | 6.8 | 13.3 | 17.4 .. 80.7 | 73.2 | 32.1 | 3.71 | PASS 13266 | 18 |
| ct4-loc-pl-8 | 3 | LOC | 8 | 11557 | 47 | 200 | **194.8** | 59.5 | 29.6 | 114.6 .. 339.1 | 71.8 | 195.3 | 7.62 | PASS 18090 | 23 |
| ct5-loc-pl-10 | 3 | LOC | 10 | 152990 | 59 | 100 | **2165.2** | 71.7 | 239.9 | 1652.3 .. 3158.4 | 94.1 | 2165.9 | 45.78 | PASS 11514 | 1358 |
| fms-loc-pl-8 | 3 | LOC | 8 | 562 | 70 | 200 | **75.6** | 11.0 | 20.2 | 36.6 .. 150.7 | 214.6 | 76.9 | 9.74 | PASS 18693 | 0 |

Timers (plant and controllers in the same container): an uncontrollable event so many ms after the step that made it possible; late = the supervisors were still on an earlier event.

| scenario | timer (ms) | uncontrollable fired | late | max late (ms) |
|---|---|---|---|---|
| ct2-loc-pl-4 | 200 | 300 | 10 | 5 |
| ct3-loc-pl-6 | 200 | 297 | 21 | 12 |
| ct4-loc-pl-8 | 500 | 300 | 82 | 104 |
| ct5-loc-pl-10 | 5000 | 148 | 43 | 505 |
| fms-loc-pl-8 | 200 | 285 | 50 | 83 |
