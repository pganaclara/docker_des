# docker_des: controle supervisório com estado cifrado, distribuído em containers

O protocolo das duas placas do [PHE-SCT](https://github.com/lacsed/PHE-SCT) —
supervisor com o estado sempre cifrado em EC-ElGamal, chave dividida entre a
placa do supervisor e a da planta — levado a **um coordenador e M nós**, um
container cada, com os **supervisores modulares locais localizados gerados pelo
UltraDES**: um controlador por supervisor modular local e por componente cujos
eventos ele controla, instalado no container desse componente, **junto com o
próprio componente da planta, também cifrado**.

- **o PHE-SCT atual** (até `8214c5b`): a planta manda o evento a cada nó, cifrado
  por uma catraca de hash a partir de uma chave efêmera; no evento as células
  se movem (permutação); uma linha de decisão por evento controlável; os
  Enc(0) num estoque sorteado no boot; NACK depois de duas vezes o intervalo
  entre linhas;
- **todo evento injetivo, como o método exige**: a localização junta estados e
  faz eventos convergirem (dois estados indo ao mesmo estado com o mesmo
  evento), o que quebra a permutação (Lema 1 / Definição 4 / Lema 2 do artigo
  da T-ASE). Um filtro (`tools/ultrades/injective.py`) pega o resultado do
  UltraDES e **separa** estados (nunca junta) até todo evento ser injetivo; a
  malha fechada é conferida de novo (por módulo e no UltraDES). O passo só move
  células, sem nenhuma soma homomórfica;
- **um container por componente da planta** (`DES_PLANTS_IN_NODES=1`): cada
  componente, cifrado, com os seus controladores; o coordenador (node0) dispara
  os eventos **controláveis** e cada **não controlável** acontece por um
  **temporizador** (`DES_UNCTRL_MS`, o tempo da operação) depois do passo que o
  tornou possível;
- **a chave das células do nó j dividida entre a planta e o nó j**: nenhum nó
  decifra sozinho, nem os nós supervisores juntos;
- **eventos locais**: um nó só fica sabendo dos eventos dos seus controladores;
- **unidades da planta em paralelo**: uma thread por nó testa as linhas daquele
  nó (`DES_CORES=2`: duas por nó);
- **D pré-calculado**: cada célula guarda `W = -k_j U`; o nó não faz nenhuma
  multiplicação escalar no passo;
- **registro encadeado a cada passo, assinado a cada K** (`DES_SIGN_EVERY`, 10);
- **re-randomização** (opcional): duas leituras da memória de um nó não têm
  nenhuma cifra em comum;
- **trabalho constante** (opcional): as mesmas somas de pontos qualquer que seja
  o evento;
- **estoque reposto entre eventos**: execuções sem fim e reinício em segundos;
- **auditoria**: o `des_audit` refaz cada nó a partir da sua semente e aponta
  qualquer desvio.

O protocolo está em [`docs/arquitetura.md`](docs/arquitetura.md). Os dois
artigos estão em [`artigos/`](artigos/): a revisão para a T-ASE do artigo das
duas placas e o artigo novo, deste repositório.

---

## Resultados

Tudo em [`docs/resultados/`](docs/resultados/) (180 execuções, uma pasta por
execução, com os logs; 3 repetições por cenário). **Só docker, nada emulado**:
máquina virtual com 4 processadores, Docker 29.9, imagem Ubuntu 26.04 com
mbedTLS 3.6, um processador por container, P-256. As duas placas entram só com
os valores medidos no artigo da T-ASE. Os controladores são os do UltraDES
depois do **filtro injetivo** (toda transição de evento é uma permutação; déficit 0
em todos os nós).

### 1. Correção

**174 execuções (fora as 6 que trapaceiam de propósito), 23 268 passos,
243 207 decisões de eventos controláveis que a planta podia executar: todas
iguais às do supervisor de referência em claro**; 93 426 registros conferidos
pela planta, 10 386 deles assinados. Nas 18 execuções auditadas (ct2, ct3 e FMS,
com re-randomização, com 10 % de perda e com 1000 eventos) o auditor refez cada
nó sem achar desvio; nós compilados para trapacear no passo 3 foram apontados no
passo 3 e na linha certa nas 6 execuções (`*-cheat`).

### 2. Os controladores localizados (UltraDES) e o filtro injetivo

| problema | monolítico | modular local | UltraDES (controladores, estados) | com convergência | filtrados (estados) | tempo (UltraDES + filtro) |
|---|---:|---:|---:|---:|---:|---:|
| ct2 | 45 | 10 + 18 | 5, 18 | 2 | 23 | 0,1 s |
| ct3 | 419 | 10 + 167 | 7, 158 | 5 | 607 | 45,6 s |
| ct4 | 4 184 | 10 + 1 661 | 9, 7 434 | 7 | 11 534 | 32,8 + 39,9 s |
| ct5 | 42 964 | 10 + 16 996 | 11, 137 717 | 9 | 152 961 | 254,6 + 1028 s |
| FMS (SFM) | 45 504 | 7 supervisores, 327 | 16, 106 | 6 | 538 | 129,9 s |

O filtro (`tools/ultrades/injective.py`) parte os estados de cada controlador do
UltraDES, sem nunca juntar, até todo evento ser injetivo; assim a completude e a
permutação do artigo da T-ASE valem sem mudança. Conferido por módulo (todos) e,
no UltraDES, `minimize(G ‖ controladores)` ≅ `minimize(monolítico)` (ct2, ct3,
FMS; nos ct4 e ct5 a composição não cabe na memória). **Custo**: nos módulos
grandes o filtro desfaz boa parte da localização (ct4 e ct5: quase cópias de
S_j). O ct6 não foi feito (maior S_j com 176 648 estados, acima dos índices de
16 bits).

### 3. As duas placas contra o localizado no docker

| problema | implementação | nós | passo | por evento | partida | multiplicações passo / evento |
|---|---|---|---|---|---|---|
| ct2 | duas placas (medido, artigo da T-ASE) | 2 | 1 119,3 ms | 1,36 s | 10,3 s | 8 / 11 |
| ct2 | **localizado, docker** | 1 + 2 | **8,7 ms** | **8,9 ms** | **0,33 s** | 6 / 6,3 |
| ct3 | duas placas (medido, artigo da T-ASE) | 2 | 2 013,1 ms | 2,25 s | 95,6 s | 12 / 15 |
| ct3 | **localizado, docker** | 1 + 3 | **14,0 ms** | **14,3 ms** | **0,66 s** | 6 / 6,3 |
| FMS | duas placas | — | não cabe (45 504 estados) | | | |
| FMS | **localizado, docker** | 1 + 8 | **45,8 ms** | **47,0 ms** | **1,59 s** | 22 / 22,3 |

Por evento, o docker é 153× (ct2) e 157× (ct3) mais rápido que as placas; a
partida, 31× e 145×. Essas razões juntam a máquina (uma multiplicação leva ~1 ms
aqui e 113,6 ms no ESP32-S3) e o método; as multiplicações no caminho crítico
isolam o método: com um controlador por nó, caem de 11 e 15 por evento para
3,3 e 3,3 (FMS: 5,3 com 16 nós).

### 4. Tempo por passo no docker (ms, média ± IC 95 %, 3 execuções)

| problema | supervisores | nós | linhas | passo | por evento |
|---|---|---|---|---|---|
| ct2 | modular local | 2 | 10 | 11,0 ± 1,5 | 11,3 |
| ct2 | **localizado** | 2 | 9 | **8,7 ± 2,4** | 8,9 |
| ct2 | localizado, re-rand. + trabalho constante | 2 | 9 | 10,3 ± 0,5 | 10,5 |
| ct3 | modular local | 2 | 14 | 40,6 ± 2,2 | 40,9 |
| ct3 | **localizado** | 3 | 13 | **14,0 ± 2,3** | 14,3 |
| ct3 | localizado, re-rand. + trabalho constante | 3 | 13 | 69,9 ± 6,9 | 70,2 |
| FMS | modular local | 7 | 52 | 64,1 ± 20,9 | 65,3 |
| FMS | **localizado** | 8 | 39 | **45,8 ± 3,4** | 47,0 |
| FMS | localizado, re-rand. + trabalho constante | 8 | 39 | 65,1 ± 14,2 | 65,9 |

| localizados (ms por passo) | ct2 | ct3 | FMS |
|---|---|---|---|
| 1 nó | 8,9 ± 1,8 | 24,5 ± 4,6 | 54,3 ± 2,8 |
| por agente (2, 3, 8 nós) | 9,4 ± 1,9 | 14,7 ± 6,9 | 41,9 ± 11,0 |
| um por nó (5, 7, 16 nós) | 9,9 ± 2,2 | 16,3 ± 5,8 | 47,6 ± 10,1 |
| por agente, **duas threads por unidade** (`*-dc`) | 5,7 ± 1,3 | 13,1 ± 1,7 | 30,1 ± 9,0 |
| um por nó, duas threads por unidade | 6,6 ± 2,1 | 13,7 ± 3,3 | 33,5 ± 12,9 |
| todo evento para todo nó (`*-all`) | 8,4 ± 2,5 | 13,9 ± 2,8 | 42,2 ± 2,5 |
| só as linhas alteradas (`*-chg`) | 4,8 ± 0,6 | 12,2 ± 0,5 | 20,5 ± 6,9 |

- No docker uma multiplicação leva ~1 ms, então o passo é dominado por somas e
  coordenação; mesmo assim o localizado filtrado leva 21 % (ct2), 66 % (ct3) e
  29 % (FMS) menos que os modulares locais.
- Distribuir ajuda onde os controladores são grandes (ct3: 24,5 ms em 1 nó,
  14,7 em 3; FMS: 54,3 em 1, 41,9 em 8); mas os 17 containers dividem 4
  processadores, e um controlador por nó não encurta mais o passo, embora as
  multiplicações no caminho crítico caiam (seção 3).
- Re-randomização + trabalho constante: +1,6 ms no ct2, mas +56 ms no ct3 e +19 ms
  no FMS, cujos nós re-randomizam até 305 e 190 células (o que o filtro deixou).
- Duas threads por unidade: −11 % a −39 %.
- Linhas alteradas: até −51 %, mas a contagem de quadros revela à rede quais nós
  o evento tocou.

### 5. Planta cifrada no container de cada componente, com temporizadores

Grupo `plants`: um container por componente da planta, com o seu modelo cifrado e
os seus controladores filtrados; o coordenador dispara os controláveis e um
temporizador dispara cada não controlável depois que as linhas cifradas dizem que
ficou possível (3 execuções; atrasado = os nós ainda estavam num evento anterior).

| problema | nós | células | passo (ms) | partida | temporizador | atrasados | atraso máx. |
|---|---|---|---|---|---|---|---|
| ct2 | 4 | 34 | 16,4 ± 0,8 | 3,0 s | 200 ms | 10 de 300 | 5 ms |
| ct3 | 6 | 624 | 31,4 ± 6,8 | 3,7 s | 200 ms | 21 de 297 | 12 ms |
| ct4 | 8 | 11 557 | 194,8 ± 59,5 | 7,6 s | 500 ms | 82 de 300 | 104 ms |
| ct5 | 10 | 152 990 | 2 165 ± 72 | 45,8 s | 5 s | 43 de 148 | 505 ms |
| FMS | 8 | 562 | 75,6 ± 11,0 | 9,7 s | 200 ms | 50 de 285 | 83 ms |

Todas as decisões certas, inclusive as da planta, tiradas só dos modelos
cifrados. O ct4 e o ct5 mostram o custo do filtro: cada nó guarda quase um
supervisor modular local inteiro.

### 6. Perda, execuções longas, reinício

- **Perda de 5 % e 10 % dos quadros**: todas as decisões certas, ao custo de
  *timeouts* (passo médio de 0,24 a 1,66 s, contra 9 a 46 ms).
- **1000 eventos do planejador** (12 execuções, estoque de 20 passos): os
  3 645 600 Enc(0) depois do boot foram sorteados **entre eventos, nenhum durante
  um passo** — a execução não tem fim; 101 343 decisões conferidas. Por evento,
  com re-randomização: 28, 466 e 340 ms (um nó que re-randomiza 305 células
  sorteia 305 Enc(0) por evento).
- **Reinício**: o maior nó tem 13 / 305 / 190 células (contra 45 / 419 / 45 504 do
  monolítico); a partida levou 0,33 / 0,66 / 1,59 s no docker.

### 7. O que vaza

- **Uma leitura de um nó** ([`docs/exposicao.md`](docs/exposicao.md)): o nó com
  mais estados guarda 29 % (ct2), 73 % (ct3) e 58 % (FMS, dos modulares locais)
  dos estados (antes do filtro: 20 %, 19 %, 10 %); com um componente por nó, 37 %
  no ct3. Nas duas placas, 100 % e todos os eventos.
- **Duas leituras** (`scripts/linkability.py`, grupo `reads`): no monolítico e
  nos localizados filtrados sem re-randomização, 100 % das células de uma leitura
  estão na seguinte (as células só se movem); **com re-randomização, 0 %**.
- **Tempo** (`scripts/timing.py`): o espalhamento entre eventos do tempo da
  última linha de cada nó é 1,2 a 4,4 vezes o desvio-padrão dentro de um evento
  (0,5 a 9,6 ms): quem mede muitos passos ainda pode separar alguns eventos. Como
  os controladores filtrados só movem células, o trabalho constante não reduz o
  espalhamento, que vem da carga do host compartilhado.

---

## Início rápido (Windows + WSL 2)

```bash
cd ~
git clone https://github.com/pganaclara/docker_des.git
cd docker_des
bash scripts/install-docker-wsl.sh     # Docker Engine no WSL, se ainda não tiver
scripts/run-all.sh                     # a suíte básica: ct2, ct3, FMS
```

`run-all.sh` cria as chaves de identidade (`scripts/make_keys.py` → `secrets/`),
constrói a imagem e roda cada cenário; tudo fica em `results/<data>-<grupo>/`,
com `tabela.md` no fim.

```bash
scripts/run-all.sh plants        # um container por componente da planta, temporizadores
scripts/run-all.sh options       # linhas alteradas; eventos para todos
scripts/run-all.sh scale         # os localizados em 1 a 16 nós
scripts/run-all.sh dualcore      # duas threads por unidade da planta
scripts/run-all.sh loss          # perda de quadros
scripts/run-all.sh plan          # 1000 eventos do planejador, estoque reposto
scripts/run-all.sh reads         # impressões das células: duas leituras se casam?
scripts/run-all.sh audit         # cada nó auditado depois
scripts/run-all.sh cheat         # nós que trapaceiam no passo 3: a auditoria acha
REPEAT=3 scripts/run-all.sh base # cada cenário 3 vezes
scripts/run.sh scenarios/fms-loc-8.env                 # um cenário, com os logs ao vivo
python3 scripts/linkability.py results/<data>-reads    # duas leituras
python3 scripts/timing.py results/<data>-base loc      # o tempo por evento
python3 scripts/exposure.py                            # o que um nó expõe
tools/ultrades/run.sh                                  # refaz os localizados com o UltraDES
```

---

## Cenários

| cenário | o que é |
|---|---|
| `{ct2,ct3,ct4,fms}-loc-pl-*` (e `ct5-loc-pl-10`) | **um container por componente da planta**, com ele (cifrado) e os seus controladores; planejador de 200 eventos, temporizador dos não controláveis |
| `{ct2,ct3}-mono-1` | o monolítico num nó: o protocolo das duas placas |
| `ct2-lmod-2`, `ct3-lmod-2`, `fms-lmod-7` | os modulares locais, um por nó |
| `ct2-loc-2`, `ct3-loc-3`, `fms-loc-8` | os localizados, um nó por cluster / máquina |
| `*-priv` | com re-randomização e trabalho constante |
| `*-chg`, `*-all` | linhas alteradas; todo evento para todo nó |
| `ct2-loc-{1,5}`, `ct3-loc-{1,7}`, `fms-loc-{1,2,4,16}` | os localizados em mais ou menos nós |
| `*-dc` | duas threads por unidade da planta, dois processadores por container |
| `loss*-*` | perda de quadros |
| `plan-*` | 1000 eventos do planejador, estoque de 20 passos |
| `reads-*` | impressões das células depois de cada passo |

## Parâmetros

| variável | padrão | o que faz |
|---|---|---|
| `DES_PROBLEM` | `cluster_tool_2` | o cabeçalho (`engine/supervisor_data_<problema>.h`) |
| `DES_FAMILY` | `LMOD` | `MONO`, `LMOD`, `LMOD_RED` ou `LOC` (localizados) |
| `DES_SUP_NODES` | `2` | M, o número de nós supervisores (1–16) |
| `DES_NODE_MAP` | por agente / blocos | o nó de cada fator, ex. `1,1,2,2,3` |
| `DES_STEPS`, `DES_SEED` | `0`, `1` | `0`: o traço do cabeçalho; N: o planejador sorteia N eventos |
| `DES_POOL_STEPS` | `0` | passos de Enc(0) sorteados no boot (0 = a execução toda); depois, reposto entre eventos |
| `DES_RERAND` | `0` | `1`: toda célula re-randomizada a cada passo |
| `DES_CONSTWORK` | `0` | `1`: as mesmas somas de pontos a cada passo |
| `DES_CHANGED_ROWS` | `0` | `1`: só as linhas dos controladores que o evento moveu |
| `DES_LOCAL_EVENTS` | `1` | `0`: todo nó recebe todo evento |
| `DES_SIGN_EVERY` | `10` | o registro é assinado a cada K passos (e no boot e no último) |
| `DES_CORES` | `1` | `2`: duas threads por unidade da planta |
| `DES_CPUS` | `1` | processadores por container |
| `DES_LOSS_PCT` | `0` | porcentagem dos quadros recebidos descartada |
| `DES_AUDIT` | `0` | `1`: a planta grava a transcrição e o `des_audit` confere cada nó |
| `DES_DUMP` | `0` | `1`: cada nó imprime uma impressão das suas células (teste de leituras) |
| `DES_PLANTS_IN_NODES` | `0` | `1`: cada componente da planta, cifrado, no nó dos seus controladores; o node0 vira coordenador |
| `DES_UNCTRL_MS` | `0` | > 0: o coordenador dispara só os controláveis; um não controlável acontece tantos ms depois do passo que o tornou possível |

## Estrutura

```
docker_des/
├── engine/      des_split.h (o protocolo), des_transport.h, os cabeçalhos dos supervisores
│                e os supervisor_loc_*.h gerados; UPSTREAM.md diz de onde vem cada um
├── tools/       ultrades/ (run.sh, localize.py, injective.py, models.py, make_header.py: localização
│                no UltraDES, filtro injetivo, verificação; o notebook do PHE-SCT),
│                check/ (conferência independente em Python puro)
├── src/         des_container_main.cpp (um nó), des_audit.cpp (o auditor)
├── scenarios/   os cenários
├── scripts/     run.sh, run-all.sh, summarize.py, table.py, linkability.py, timing.py,
│                exposure.py, make_keys.py, install-docker-wsl.sh
├── docs/        arquitetura.md, exposicao.md, literatura.md, resultados/
└── artigos/     tase/ (o artigo das duas placas, revisado para a T-ASE), distribuido/ (este)
```

## Versões anteriores

Este é o único ramo. O histórico tem as versões anteriores: o protocolo 7
(commits `e5768e8` e `1d9f6f5`, candidatos para toda transição e chave N-de-N) e o
motor `des_distributed` do `esp32_crypto` usado na dissertação (commit `c35c80c`,
que era a ponta do antigo ramo `claude/stoic-wright-2cvuft`).
