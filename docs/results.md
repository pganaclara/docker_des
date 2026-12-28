# Results

2026-12-28, protocol 11, 3 runs per scenario, on a virtual machine with 4 processors. Times in ms: mean of the runs and 95 % confidence interval. Each section is a group of `scripts/run-all.sh`, which rebuilds the table in `results/`; the scenario names are explained in the README.

## Monolithic, local modular and localized supervisors (`base`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-mono-1 | 1 | 45 | 7 | 28 | **7.9** | 1.7 | 8.0 | 0.30 | PASS 513 |
| ct2-lmod-2 | 2 | 28 | 10 | 28 | **6.7** | 2.0 | 6.8 | 0.23 | PASS 513 |
| ct2-loc-2 | 2 | 23 | 9 | 28 | **5.8** | 1.5 | 6.3 | 0.22 | PASS 513 |
| ct3-mono-1 | 1 | 419 | 11 | 44 | **63.9** | 4.0 | 64.0 | 1.12 | PASS 1284 |
| ct3-lmod-2 | 2 | 177 | 14 | 44 | **28.8** | 2.0 | 29.0 | 0.72 | PASS 1284 |
| ct3-loc-3 | 3 | 607 | 13 | 44 | **10.8** | 4.3 | 11.0 | 0.54 | PASS 1284 |
| fms-lmod-7 | 7 | 327 | 52 | 44 | **45.5** | 1.3 | 45.9 | 1.07 | PASS 1677 |
| fms-loc-8 | 8 | 538 | 39 | 44 | **29.9** | 5.5 | 31.6 | 1.29 | PASS 1677 |
| ct2-loc-2+priv | 2 | 23 | 9 | 28 | **6.5** | 0.8 | 21.9 | 0.05 | PASS 513 |
| ct3-loc-3+priv | 3 | 607 | 13 | 44 | **48.9** | 5.2 | 365.6 | 0.97 | PASS 1284 |
| fms-loc-8+priv | 8 | 538 | 39 | 44 | **62.6** | 14.8 | 281.2 | 0.71 | PASS 1677 |

## One container per plant component, with timers (`plants`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-pl-4 | 4 | 34 | 23 | 200 | **9.9** | 0.7 | 10.0 | 2.38 | PASS 8442 |
| ct3-loc-pl-6 | 6 | 624 | 35 | 200 | **19.0** | 4.2 | 19.4 | 3.11 | PASS 13266 |
| ct4-loc-pl-8 | 8 | 11557 | 47 | 200 | **146.2** | 17.4 | 146.5 | 5.93 | PASS 18090 |
| ct5-loc-pl-10 | 10 | 152990 | 59 | 100 | **1582.0** | 123.8 | 1582.4 | 33.64 | PASS 11514 |
| fms-loc-pl-8 | 8 | 562 | 70 | 200 | **47.7** | 1.3 | 48.2 | 8.08 | PASS 18693 |

Timers (plant and controllers in the same container): an uncontrollable event so many ms after the step that made it possible; late = the supervisors were still on an earlier event.

| scenario | timer (ms) | uncontrollable fired | late | max late (ms) |
|---|---|---|---|---|
| ct2-loc-pl-4 | 200 | 300 | 0 | 2 |
| ct3-loc-pl-6 | 200 | 297 | 8 | 7 |
| ct4-loc-pl-8 | 500 | 297 | 91 | 112 |
| ct5-loc-pl-10 | 5000 | 148 | 47 | 644 |
| fms-loc-pl-8 | 200 | 285 | 73 | 69 |

## Only the changed rows; every event to every node (`options`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-2+chg | 2 | 23 | 9 | 28 | **3.3** | 0.1 | 3.5 | 0.21 | PASS 513 |
| ct2-loc-2+all | 2 | 23 | 9 | 28 | **5.7** | 0.2 | 5.8 | 0.21 | PASS 513 |
| ct3-loc-3+chg | 3 | 607 | 13 | 44 | **8.3** | 0.4 | 8.5 | 0.50 | PASS 1284 |
| ct3-loc-3+all | 3 | 607 | 13 | 44 | **9.5** | 0.8 | 9.8 | 0.52 | PASS 1284 |
| fms-loc-8+chg | 8 | 538 | 39 | 44 | **13.9** | 0.7 | 14.3 | 1.19 | PASS 1677 |
| fms-loc-8+all | 8 | 538 | 39 | 44 | **28.6** | 0.1 | 29.5 | 1.25 | PASS 1677 |

## The localized controllers on more or fewer nodes (`scale`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-2+n1 | 1 | 23 | 9 | 28 | **6.1** | 0.3 | 6.2 | 0.31 | PASS 513 |
| ct2-loc-2 | 2 | 23 | 9 | 28 | **5.5** | 1.2 | 5.7 | 0.21 | PASS 513 |
| ct2-loc-2+n5 | 5 | 23 | 9 | 28 | **6.6** | 1.9 | 6.9 | 0.12 | PASS 513 |
| ct3-loc-3+n1 | 1 | 607 | 13 | 44 | **18.7** | 2.2 | 18.8 | 1.31 | PASS 1284 |
| ct3-loc-3 | 3 | 607 | 13 | 44 | **9.5** | 0.3 | 9.7 | 0.51 | PASS 1284 |
| ct3-loc-3+n7 | 7 | 607 | 13 | 44 | **10.5** | 1.1 | 11.1 | 0.35 | PASS 1284 |
| fms-loc-8+n1 | 1 | 538 | 39 | 44 | **39.2** | 0.6 | 39.3 | 2.44 | PASS 1677 |
| fms-loc-8+n2 | 2 | 538 | 39 | 44 | **27.6** | 0.3 | 27.7 | 1.23 | PASS 1677 |
| fms-loc-8+n4 | 4 | 538 | 39 | 44 | **27.9** | 1.4 | 28.1 | 1.14 | PASS 1677 |
| fms-loc-8 | 8 | 538 | 39 | 44 | **29.0** | 1.5 | 30.4 | 1.18 | PASS 1677 |
| fms-loc-8+n16 | 16 | 538 | 39 | 44 | **32.9** | 0.6 | 34.6 | 0.88 | PASS 1677 |

## Two threads per plant unit (`dualcore`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-2+dc | 2 | 23 | 9 | 28 | **3.9** | 0.3 | 4.1 | 0.21 | PASS 513 |
| ct2-loc-2+n5+dc | 5 | 23 | 9 | 28 | **4.5** | 0.5 | 4.8 | 0.12 | PASS 513 |
| ct3-loc-3+dc | 3 | 607 | 13 | 44 | **9.2** | 0.1 | 9.4 | 0.50 | PASS 1284 |
| ct3-loc-3+n7+dc | 7 | 607 | 13 | 44 | **9.4** | 0.4 | 9.8 | 0.35 | PASS 1284 |
| fms-loc-8+dc | 8 | 538 | 39 | 44 | **21.9** | 0.8 | 22.3 | 1.18 | PASS 1677 |
| fms-loc-8+n16+dc | 16 | 538 | 39 | 44 | **22.8** | 1.3 | 23.6 | 0.81 | PASS 1677 |

## Frame loss (`loss`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-2+loss5 | 2 | 23 | 9 | 28 | **285.6** | 423.2 | 460.0 | 0.21 | PASS 513 |
| ct2-loc-2+loss10 | 2 | 23 | 9 | 28 | **498.3** | 251.8 | 738.4 | 0.21 | PASS 513 |
| ct3-loc-3+loss10+priv | 3 | 607 | 13 | 44 | **932.4** | 145.3 | 1399.1 | 0.93 | PASS 1284 |
| fms-loc-8+loss10+priv | 8 | 538 | 39 | 44 | **1729.7** | 370.8 | 2151.6 | 0.68 | PASS 1677 |

## 1000 events of the planner (`plan`)

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-2+plan+priv | 2 | 23 | 9 | 1000 | **6.2** | 0.1 | 21.2 | 0.05 | PASS 16275 |
| ct3-loc-3+plan+priv | 3 | 607 | 13 | 1000 | **45.6** | 0.4 | 353.3 | 0.94 | PASS 25590 |
| fms-loc-8+plan+priv | 8 | 538 | 39 | 1000 | **58.0** | 1.3 | 267.0 | 0.60 | PASS 33888 |
| ct3-mono-1+plan | 1 | 419 | 11 | 1000 | **59.5** | 1.9 | 70.7 | 0.72 | PASS 25590 |

## Reading the whole memory (`reads`)

A reader of the whole memory of a node predicts 100 % of the cells of the step already in the stock; of the later steps, 100 % without re-randomization and **0 %** with it (`+priv`), in every node.

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct3-mono-1+reads | 1 | 419 | 11 | 44 | **65.9** | 17.0 | 66.1 | 1.08 | PASS 1284 |
| ct3-loc-3+reads | 3 | 607 | 13 | 44 | **11.4** | 6.1 | 11.7 | 0.52 | PASS 1284 |
| ct3-loc-3+reads+priv | 3 | 607 | 13 | 44 | **153.7** | 23.1 | 468.8 | 0.97 | PASS 1284 |
| fms-loc-8+reads | 8 | 538 | 39 | 44 | **29.3** | 1.5 | 29.8 | 1.20 | PASS 1677 |
| fms-loc-8+reads+priv | 8 | 538 | 39 | 44 | **142.8** | 28.0 | 363.8 | 0.64 | PASS 1677 |

## Control: the same read without the fresh randomness (`reads-old`)

Without the fresh randomness, re-randomization does not protect: the reader predicts 100 % of the cells, up to the end of the test (10 steps).

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct3-loc-3+reads+priv | 3 | 607 | 13 | 44 | **217.1** | 57.9 | 544.7 | 1.10 | PASS 1284 |
| fms-loc-8+reads+priv | 8 | 538 | 39 | 44 | **201.4** | 11.7 | 417.4 | 0.67 | PASS 1677 |

## Audited runs (`audit`)

The auditor rebuilt every node of the 18 runs and found no deviation.

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-mono-1 | 1 | 45 | 7 | 28 | **8.6** | 7.0 | 8.8 | 0.32 | PASS 513 |
| ct2-loc-2 | 2 | 23 | 9 | 28 | **5.9** | 4.7 | 6.2 | 0.21 | PASS 513 |
| ct3-loc-3+priv | 3 | 607 | 13 | 44 | **59.9** | 32.2 | 384.6 | 0.94 | PASS 1284 |
| fms-loc-8+priv | 8 | 538 | 39 | 44 | **72.6** | 39.4 | 310.7 | 0.84 | PASS 1677 |
| ct2-loc-2+loss10 | 2 | 23 | 9 | 28 | **562.0** | 332.7 | 859.6 | 0.21 | PASS 513 |
| ct2-loc-2+plan+priv | 2 | 23 | 9 | 1000 | **8.2** | 5.3 | 25.4 | 0.07 | PASS 16275 |

## Nodes that cheat at step 3 (`cheat`)

The deviation is on purpose: the plant sees a wrong decision, and the auditor pointed out step 3 and the right row in all 30 audits.

| scenario | nodes | states | rows | steps | step (ms) | ±CI95 | per event (ms) | boot (s) | decisions |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ct2-loc-2 | 2 | 23 | 9 | 28 | **5.8** | 0.7 | 5.9 | 0.21 | FAIL 513 |
| fms-loc-8 | 8 | 538 | 39 | 44 | **29.0** | 0.4 | 29.9 | 1.16 | FAIL 1677 |
