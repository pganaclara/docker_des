# O que uma leitura da memória de um nó expõe

Gerado por `scripts/exposure.py` a partir dos cabeçalhos. A participação é sobre o monolítico (cluster tools até 4 clusters) ou sobre a soma dos modulares locais (ct5 e FMS, sem monolítico no cabeçalho). Na implantação com um nó por componente da planta, o nó guarda também o seu componente (cifrado, "plant"), que não entra nas participações, mas entra no alfabeto.

| problem | deployment | node | holds | states (share) | transitions (share) | events of its alphabet | steps of the trace it is told | decisions it computes |
|---|---|---|---|---|---|---|---|---|
| ct2 | monolithic, 1 node | 1 | Mono | 45 (100 %) | 74 (100 %) | 14 of 14 | 28 of 28 | 11 13 15 17 21 25 27 |
| ct2 | local modular, 2 nodes | 1 | S0 | 10 (22 %) | 16 (22 %) | 8 of 14 | 16 of 28 | 11 13 15 17 |
| ct2 | local modular, 2 nodes | 2 | S1 | 18 (40 %) | 32 (43 %) | 12 of 14 | 24 of 28 | 11 13 15 21 25 27 |
| ct2 | localized (UltraDES), 2 nodes | 1 | LOC(R1‖C1‖E1; R1) LOC(R1‖C1‖E1; C1) LOC(R1‖R2‖C2‖E1_2‖E2; R1) | 9 (20 %) | 28 (38 %) | 9 of 14 | 18 of 28 | 11 13 15 17 |
| ct2 | localized (UltraDES), 2 nodes | 2 | LOC(R1‖R2‖C2‖E1_2‖E2; R2) LOC(R1‖R2‖C2‖E1_2‖E2; C2) | 9 (20 %) | 25 (34 %) | 12 of 14 | 24 of 28 | 21 25 27 |
| ct2 | one node per plant component, 4 nodes | 1 | LOC(R1‖C1‖E1; R1) LOC(R1‖R2‖C2‖E1_2‖E2; R1) plant R1 | 6 (13 %) | 24 (32 %) | 8 of 14 | 16 of 28 | 11 13 15 |
| ct2 | one node per plant component, 4 nodes | 2 | LOC(R1‖C1‖E1; C1) plant C1 | 3 (7 %) | 4 (5 %) | 4 of 14 | 8 of 28 | 17 |
| ct2 | one node per plant component, 4 nodes | 3 | LOC(R1‖R2‖C2‖E1_2‖E2; R2) plant R2 | 5 (11 %) | 9 (12 %) | 9 of 14 | 18 of 28 | 21 25 |
| ct2 | one node per plant component, 4 nodes | 4 | LOC(R1‖R2‖C2‖E1_2‖E2; C2) plant C2 | 4 (9 %) | 16 (22 %) | 8 of 14 | 16 of 28 | 27 |
| ct3 | monolithic, 1 node | 1 | Mono | 419 (100 %) | 972 (100 %) | 22 of 22 | 44 of 44 | 11 13 15 17 21 23 25 27 31 35 37 |
| ct3 | local modular, 2 nodes | 1 | S0 | 10 (2 %) | 16 (2 %) | 8 of 22 | 16 of 44 | 11 13 15 17 |
| ct3 | local modular, 2 nodes | 2 | S1 | 167 (40 %) | 405 (42 %) | 20 of 22 | 40 of 44 | 11 13 15 21 23 25 27 31 35 37 |
| ct3 | localized (UltraDES), 3 nodes | 1 | LOC(R1‖C1‖E1; R1) LOC(R1‖C1‖E1; C1) LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; R1) | 16 (4 %) | 58 (6 %) | 12 of 22 | 24 of 44 | 11 13 15 17 |
| ct3 | localized (UltraDES), 3 nodes | 2 | LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; R2) LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; C2) | 64 (15 %) | 346 (36 %) | 20 of 22 | 40 of 44 | 21 23 25 27 |
| ct3 | localized (UltraDES), 3 nodes | 3 | LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; R3) LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; C3) | 78 (19 %) | 388 (40 %) | 20 of 22 | 40 of 44 | 31 35 37 |
| ct3 | one node per plant component, 6 nodes | 1 | LOC(R1‖C1‖E1; R1) LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; R1) plant R1 | 13 (3 %) | 54 (6 %) | 11 of 22 | 22 of 44 | 11 13 15 |
| ct3 | one node per plant component, 6 nodes | 2 | LOC(R1‖C1‖E1; C1) plant C1 | 3 (1 %) | 4 (0 %) | 4 of 22 | 8 of 44 | 17 |
| ct3 | one node per plant component, 6 nodes | 3 | LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; R2) plant R2 | 41 (10 %) | 221 (23 %) | 20 of 22 | 40 of 44 | 21 23 25 |
| ct3 | one node per plant component, 6 nodes | 4 | LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; C2) plant C2 | 23 (5 %) | 125 (13 %) | 18 of 22 | 36 of 44 | 27 |
| ct3 | one node per plant component, 6 nodes | 5 | LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; R3) plant R3 | 42 (10 %) | 189 (19 %) | 20 of 22 | 40 of 44 | 31 35 |
| ct3 | one node per plant component, 6 nodes | 6 | LOC(R1‖R2‖C2‖R3‖C3‖E1_2‖E2_3‖E2‖E3; C3) plant C3 | 36 (9 %) | 199 (20 %) | 20 of 22 | 40 of 44 | 37 |
| FMS | local modular, 7 nodes | 1 | S0 | 18 (6 %) | 40 (4 %) | 12 of 31 | 20 of 44 | 11 31 33 35 37 39 |
| FMS | local modular, 7 nodes | 2 | S1 | 18 (6 %) | 40 (4 %) | 12 of 31 | 20 of 44 | 21 31 33 35 37 39 |
| FMS | local modular, 7 nodes | 3 | S2 | 18 (6 %) | 36 (4 %) | 12 of 31 | 20 of 44 | 31 33 35 37 39 41 |
| FMS | local modular, 7 nodes | 4 | S3 | 21 (6 %) | 42 (4 %) | 14 of 31 | 20 of 44 | 31 33 35 37 39 51 53 |
| FMS | local modular, 7 nodes | 5 | S4 | 44 (13 %) | 121 (13 %) | 15 of 31 | 22 of 44 | 31 33 35 37 39 61 63 65 |
| FMS | local modular, 7 nodes | 6 | S5 | 44 (13 %) | 121 (13 %) | 15 of 31 | 22 of 44 | 31 33 35 37 39 61 63 65 |
| FMS | local modular, 7 nodes | 7 | S6 | 164 (50 %) | 553 (58 %) | 21 of 31 | 28 of 44 | 31 33 35 37 39 61 63 65 71 73 81 |
| FMS | localized (UltraDES), 8 nodes | 1 | LOC(C1‖Robot‖E1; C1) | 2 (1 %) | 3 (0 %) | 3 of 31 | 6 of 44 | 11 |
| FMS | localized (UltraDES), 8 nodes | 2 | LOC(C2‖Robot‖E2; C2) | 2 (1 %) | 3 (0 %) | 3 of 31 | 6 of 44 | 21 |
| FMS | localized (UltraDES), 8 nodes | 3 | LOC(C1‖Robot‖E1; Robot) LOC(C2‖Robot‖E2; Robot) LOC(Mill‖Robot‖E3; Robot) LOC(Lathe‖Robot‖E4; Robot) LOC(Robot‖AM‖E5; Robot) LOC(Robot‖AM‖E6; Robot) LOC(Robot‖AM‖C3‖PD‖E7‖E8; Robot) | 23 (7 %) | 155 (16 %) | 18 of 31 | 28 of 44 | 31 33 35 37 39 |
| FMS | localized (UltraDES), 8 nodes | 4 | LOC(Mill‖Robot‖E3; Mill) | 3 (1 %) | 4 (0 %) | 4 of 31 | 8 of 44 | 41 |
| FMS | localized (UltraDES), 8 nodes | 5 | LOC(Lathe‖Robot‖E4; Lathe) | 3 (1 %) | 7 (1 %) | 7 of 31 | 8 of 44 | 51 53 |
| FMS | localized (UltraDES), 8 nodes | 6 | LOC(Robot‖AM‖E5; AM) LOC(Robot‖AM‖E6; AM) LOC(Robot‖AM‖C3‖PD‖E7‖E8; AM) | 27 (8 %) | 193 (20 %) | 21 of 31 | 28 of 44 | 61 63 65 |
| FMS | localized (UltraDES), 8 nodes | 7 | LOC(Robot‖AM‖C3‖PD‖E7‖E8; C3) | 12 (4 %) | 43 (5 %) | 13 of 31 | 14 of 44 | 71 73 |
| FMS | localized (UltraDES), 8 nodes | 8 | LOC(Robot‖AM‖C3‖PD‖E7‖E8; PD) | 34 (10 %) | 206 (22 %) | 21 of 31 | 28 of 44 | 81 |
| FMS | one node per plant component, 8 nodes | 1 | LOC(C1‖Robot‖E1; C1) plant C1 | 2 (1 %) | 3 (0 %) | 3 of 31 | 6 of 44 | 11 |
| FMS | one node per plant component, 8 nodes | 2 | LOC(C2‖Robot‖E2; C2) plant C2 | 2 (1 %) | 3 (0 %) | 3 of 31 | 6 of 44 | 21 |
| FMS | one node per plant component, 8 nodes | 3 | LOC(C1‖Robot‖E1; Robot) LOC(C2‖Robot‖E2; Robot) LOC(Mill‖Robot‖E3; Robot) LOC(Lathe‖Robot‖E4; Robot) LOC(Robot‖AM‖E5; Robot) LOC(Robot‖AM‖E6; Robot) LOC(Robot‖AM‖C3‖PD‖E7‖E8; Robot) plant Robot | 23 (7 %) | 155 (16 %) | 18 of 31 | 28 of 44 | 31 33 35 37 39 |
| FMS | one node per plant component, 8 nodes | 4 | LOC(Mill‖Robot‖E3; Mill) plant Mill | 3 (1 %) | 4 (0 %) | 4 of 31 | 8 of 44 | 41 |
| FMS | one node per plant component, 8 nodes | 5 | LOC(Lathe‖Robot‖E4; Lathe) plant Lathe | 3 (1 %) | 7 (1 %) | 7 of 31 | 8 of 44 | 51 53 |
| FMS | one node per plant component, 8 nodes | 6 | LOC(Robot‖AM‖E5; AM) LOC(Robot‖AM‖E6; AM) LOC(Robot‖AM‖C3‖PD‖E7‖E8; AM) plant AM | 27 (8 %) | 193 (20 %) | 21 of 31 | 28 of 44 | 61 63 65 |
| FMS | one node per plant component, 8 nodes | 7 | LOC(Robot‖AM‖C3‖PD‖E7‖E8; C3) plant C3 | 12 (4 %) | 43 (5 %) | 13 of 31 | 14 of 44 | 71 73 |
| FMS | one node per plant component, 8 nodes | 8 | LOC(Robot‖AM‖C3‖PD‖E7‖E8; PD) plant PD | 34 (10 %) | 206 (22 %) | 21 of 31 | 28 of 44 | 81 |
