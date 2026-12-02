# O que uma leitura da memória de um nó expõe

Gerado por `scripts/exposure.py` a partir dos cabeçalhos. A participação é sobre o monolítico (cluster tools) ou sobre a soma dos modulares locais (FMS, sem monolítico no cabeçalho).

| problem | deployment | node | holds | states (share) | transitions (share) | events of its alphabet | steps of the trace it is told | decisions it computes |
|---|---|---|---|---|---|---|---|---|
| ct2 | monolithic, 1 node | 1 | Mono | 45 (100 %) | 74 (100 %) | 14 of 14 | 28 of 28 | 11 13 15 17 21 25 27 |
| ct2 | local modular, 2 nodes | 1 | S0 | 10 (22 %) | 16 (22 %) | 8 of 14 | 16 of 28 | 11 13 15 17 |
| ct2 | local modular, 2 nodes | 2 | S1 | 18 (40 %) | 32 (43 %) | 12 of 14 | 24 of 28 | 11 13 15 21 25 27 |
| ct2 | localized, 2 nodes | 1 | L11 L13 L15 L17 | 9 (20 %) | 14 (19 %) | 8 of 14 | 16 of 28 | 11 13 15 17 |
| ct2 | localized, 2 nodes | 2 | L21 L25 L27 | 6 (13 %) | 6 (8 %) | 6 of 14 | 12 of 28 | 21 25 27 |
| ct3 | monolithic, 1 node | 1 | Mono | 419 (100 %) | 972 (100 %) | 22 of 22 | 44 of 44 | 11 13 15 17 21 23 25 27 31 35 37 |
| ct3 | local modular, 2 nodes | 1 | S0 | 10 (2 %) | 16 (2 %) | 8 of 22 | 16 of 44 | 11 13 15 17 |
| ct3 | local modular, 2 nodes | 2 | S1 | 167 (40 %) | 405 (42 %) | 20 of 22 | 40 of 44 | 11 13 15 21 23 25 27 31 35 37 |
| ct3 | localized, 3 nodes | 1 | L11 L13 L15 L17 | 16 (4 %) | 60 (6 %) | 13 of 22 | 26 of 44 | 11 13 15 17 |
| ct3 | localized, 3 nodes | 2 | L21 L23 L25 L27 | 23 (5 %) | 129 (13 %) | 17 of 22 | 34 of 44 | 21 23 25 27 |
| ct3 | localized, 3 nodes | 3 | L31 L35 L37 | 6 (1 %) | 6 (1 %) | 6 of 22 | 12 of 44 | 31 35 37 |
| FMS | local modular, 7 nodes | 1 | S0 | 18 (6 %) | 40 (4 %) | 12 of 31 | 20 of 44 | 11 31 33 35 37 39 |
| FMS | local modular, 7 nodes | 2 | S1 | 18 (6 %) | 40 (4 %) | 12 of 31 | 20 of 44 | 21 31 33 35 37 39 |
| FMS | local modular, 7 nodes | 3 | S2 | 18 (6 %) | 36 (4 %) | 12 of 31 | 20 of 44 | 31 33 35 37 39 41 |
| FMS | local modular, 7 nodes | 4 | S3 | 21 (6 %) | 42 (4 %) | 14 of 31 | 20 of 44 | 31 33 35 37 39 51 53 |
| FMS | local modular, 7 nodes | 5 | S4 | 44 (13 %) | 121 (13 %) | 15 of 31 | 22 of 44 | 31 33 35 37 39 61 63 65 |
| FMS | local modular, 7 nodes | 6 | S5 | 44 (13 %) | 121 (13 %) | 15 of 31 | 22 of 44 | 31 33 35 37 39 61 63 65 |
| FMS | local modular, 7 nodes | 7 | S6 | 164 (50 %) | 553 (58 %) | 21 of 31 | 28 of 44 | 31 33 35 37 39 61 63 65 71 73 81 |
| FMS | localized, 8 nodes | 1 | L11 | 2 (1 %) | 3 (0 %) | 3 of 31 | 6 of 44 | 11 |
| FMS | localized, 8 nodes | 2 | L21 | 2 (1 %) | 3 (0 %) | 3 of 31 | 6 of 44 | 21 |
| FMS | localized, 8 nodes | 3 | L31 L33 L35 L37 L39 | 15 (5 %) | 37 (4 %) | 18 of 31 | 28 of 44 | 31 33 35 37 39 |
| FMS | localized, 8 nodes | 4 | L41 | 2 (1 %) | 2 (0 %) | 2 of 31 | 4 of 44 | 41 |
| FMS | localized, 8 nodes | 5 | L51 L53 | 4 (1 %) | 6 (1 %) | 3 of 31 | 4 of 44 | 51 53 |
| FMS | localized, 8 nodes | 6 | L61 L63 L65 | 6 (2 %) | 6 (1 %) | 6 of 31 | 8 of 44 | 61 63 65 |
| FMS | localized, 8 nodes | 7 | L71 L73 | 4 (1 %) | 4 (0 %) | 4 of 31 | 4 of 44 | 71 73 |
| FMS | localized, 8 nodes | 8 | L81 | 2 (1 %) | 2 (0 %) | 2 of 31 | 2 of 44 | 81 |
