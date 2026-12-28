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
  evento), o que quebra a permutação. Um filtro (`tools/ultrades/injective.py`) pega o resultado do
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
- **re-randomização** (opcional): com aleatoriedade nova a cada passo, duas leituras
  da memória inteira de um nó não se casam, fora o passo que já estava no estoque;
- **trabalho constante** (opcional): as mesmas somas de pontos qualquer que seja
  o evento;
- **estoque reposto entre eventos**: execuções sem fim e reinício em segundos;
- **auditoria**: o `des_audit` refaz cada nó a partir da sua semente e aponta
  qualquer desvio.

O protocolo está em [`docs/arquitetura.md`](docs/arquitetura.md).

---

## Resultados

Todas as tabelas estão em [`docs/resultados.md`](docs/resultados.md) (186 execuções,
3 repetições por cenário). **Só docker, nada emulado**:
máquina virtual com 4 processadores, Docker 29.9, imagem Ubuntu 26.04 com
mbedTLS 3.6, um processador por container, P-256. Os controladores são os do UltraDES
depois do **filtro injetivo** (toda transição de evento é uma permutação; déficit 0
em todos os nós).

### 1. Correção

**174 execuções (fora as 6 que trapaceiam de propósito e as 6 do controle `reads-old`), 23 268 passos,
243 207 decisões de eventos controláveis que a planta podia executar: todas
iguais às do supervisor de referência em claro**; 93 426 registros conferidos
pela planta, 10 386 deles assinados. Nas 18 execuções auditadas (ct2, ct3 e FMS,
com re-randomização, com 10 % de perda e com 1000 eventos) o auditor refez cada
nó sem achar desvio; nós compilados para trapacear no passo 3 foram apontados no
passo 3 e na linha certa nas 6 execuções (grupo `cheat`).

### 2. Os controladores localizados (UltraDES) e o filtro injetivo

| problema | monolítico | modular local | UltraDES (controladores, estados) | com convergência | filtrados (estados) | tempo (UltraDES + filtro) |
|---|---:|---:|---:|---:|---:|---:|
| ct2 | 45 | 10 + 18 | 5, 18 | 2 | 23 | 0,1 s |
| ct3 | 419 | 10 + 167 | 7, 158 | 5 | 607 | 45,6 s |
| ct4 | 4 184 | 10 + 1 661 | 9, 7 434 | 7 | 11 534 | 32,8 + 39,9 s |
| ct5 | 42 964 | 10 + 16 996 | 11, 137 717 | 9 | 152 961 | 254,6 + 1028 s |
| FMS (SFM) | 45 504 | 7 supervisores, 327 | 16, 106 | 6 | 538 | 129,9 s |

O filtro (`tools/ultrades/injective.py`) parte os estados de cada controlador do
UltraDES, sem nunca juntar, até todo evento ser injetivo; assim cada
evento vira uma permutação das células. Completar o evento
revertendo as suas transições **não** serve aqui: em 143 dos 997 pares controlador/evento
o evento sai de um estado em que ele mesmo entra, e reverter não dá uma
permutação. O motor sempre usou outra regra (liga cada estado em que o evento só
entra a um de que ele só sai), que dá nos 997. Conferido por módulo (todos) e,
no UltraDES, `minimize(G ‖ controladores)` ≅ `minimize(monolítico)` (ct2, ct3,
FMS; nos ct4 e ct5 a composição não cabe na memória). `tools/check/check.py`, em
Python puro, refaz os supervisores e confere os cinco, ct4 e ct5 inclusive, contra
o monolítico, estado a estado (~10 s). **Custo**: nos módulos
grandes o filtro desfaz boa parte da localização (ct4 e ct5: quase cópias de
S_j). O ct6 não foi feito (maior S_j com 176 648 estados, acima dos índices de
16 bits).

### 3. O monolítico contra os localizados

| problema | supervisores | nós | passo | por evento | partida | multiplicações no caminho crítico do passo |
|---|---|---|---|---|---|---|
| ct2 | monolítico | 1 + 1 | 7,9 ms | 8,0 ms | 0,30 s | 7 |
| ct2 | **localizados** | 1 + 2 | **5,8 ms** | **6,3 ms** | **0,22 s** | 6 |
| ct3 | monolítico | 1 + 1 | 63,9 ms | 64,0 ms | 1,12 s | 11 |
| ct3 | **localizados** | 1 + 3 | **10,8 ms** | **11,0 ms** | **0,54 s** | 6 |
| FMS | **localizados** | 1 + 8 | **29,9 ms** | **31,6 ms** | **1,29 s** | 22 |

Na mesma máquina, os localizados são 1,3× (ct2) e 5,8× (ct3) mais rápidos por
evento que o monolítico. **Com re-randomização**, um evento leva 21,9 ms (ct2),
365,6 ms (ct3) e 281,2 ms (FMS); quase tudo é o sorteio dos Enc(0) entre eventos.
Com um controlador por nó, o caminho crítico cai para 3 multiplicações no ct2 e no
ct3 e 5 no FMS (16 nós).

### 4. Tempo por passo no docker (ms, média ± IC 95 %, 3 execuções)

| problema | supervisores | nós | linhas | passo | por evento |
|---|---|---|---|---|---|
| ct2 | monolítico | 1 | 7 | 7,9 ± 1,7 | 8,0 |
| ct2 | modular local | 2 | 10 | 6,7 ± 2,0 | 6,8 |
| ct2 | **localizado** | 2 | 9 | **5,8 ± 1,5** | 6,3 |
| ct2 | localizado, re-rand. + trabalho constante | 2 | 9 | 6,5 ± 0,8 | 21,9 |
| ct3 | monolítico | 1 | 11 | 63,9 ± 4,0 | 64,0 |
| ct3 | modular local | 2 | 14 | 28,8 ± 2,0 | 29,0 |
| ct3 | **localizado** | 3 | 13 | **10,8 ± 4,3** | 11,0 |
| ct3 | localizado, re-rand. + trabalho constante | 3 | 13 | 48,9 ± 5,2 | 365,6 |
| FMS | modular local | 7 | 52 | 45,5 ± 1,3 | 45,9 |
| FMS | **localizado** | 8 | 39 | **29,9 ± 5,5** | 31,6 |
| FMS | localizado, re-rand. + trabalho constante | 8 | 39 | 62,6 ± 14,8 | 281,2 |

O "por evento" inclui o tempo entre os passos e, com re-randomização, a reposição
do estoque de Enc(0).

| localizados (ms por passo) | ct2 | ct3 | FMS |
|---|---|---|---|
| 1 nó | 6,1 ± 0,3 | 18,7 ± 2,2 | 39,2 ± 0,6 |
| por agente (2, 3, 8 nós) | 5,5 ± 1,2 | 9,5 ± 0,3 | 29,0 ± 1,5 |
| um por nó (5, 7, 16 nós) | 6,6 ± 1,9 | 10,5 ± 1,1 | 32,9 ± 0,6 |
| por agente, **duas threads por unidade** (`+dc`) | 3,9 ± 0,3 | 9,2 ± 0,1 | 21,9 ± 0,8 |
| um por nó, duas threads por unidade | 4,5 ± 0,5 | 9,4 ± 0,4 | 22,8 ± 1,3 |
| todo evento para todo nó (`+all`) | 5,7 ± 0,2 | 9,5 ± 0,8 | 28,6 ± 0,1 |
| só as linhas alteradas (`+chg`) | 3,3 ± 0,1 | 8,3 ± 0,4 | 13,9 ± 0,7 |

- Por evento, o localizado filtrado leva 62 % (ct3) e 31 % (FMS) menos que os
  modulares locais; no ct2 a diferença está dentro dos intervalos de confiança.
- Distribuir ajuda onde os controladores são grandes (ct3: 18,7 ms em 1 nó, 9,5 em
  3; FMS: 39,2 em 1, 29,0 em 8); mas até 17 containers dividem 4 processadores, e
  um controlador por nó não encurta mais o passo, embora as multiplicações no
  caminho crítico caiam (seção 3).
- Re-randomizar custa, no passo, ~0,13 ms por célula: +1 ms no ct2, +38 ms no ct3 e
  +33 ms no FMS, cujos nós têm até 305 e 190 células (o que o filtro deixou).
- Duas threads por unidade: −29 % (ct2), −24 % (FMS), quase nada no ct3.
- Linhas alteradas: até −52 %, mas a contagem de quadros revela à rede quais nós
  o evento tocou.

### 5. Planta cifrada no container de cada componente, com temporizadores

Grupo `plants`: um container por componente da planta, com o seu modelo cifrado e
os seus controladores filtrados; o coordenador dispara os controláveis e um
temporizador dispara cada não controlável depois que as linhas cifradas dizem que
ficou possível (3 execuções; atrasado = os nós ainda estavam num evento anterior).

| problema | nós | células | passo (ms) | partida | temporizador | atrasados | atraso máx. |
|---|---|---|---|---|---|---|---|
| ct2 | 4 | 34 | 9,9 ± 0,7 | 2,4 s | 200 ms | 0 de 300 | – |
| ct3 | 6 | 624 | 19,0 ± 4,2 | 3,1 s | 200 ms | 8 de 297 | 7 ms |
| ct4 | 8 | 11 557 | 146,2 ± 17,4 | 5,9 s | 500 ms | 91 de 297 | 112 ms |
| ct5 | 10 | 152 990 | 1 582 ± 124 | 33,6 s | 5 s | 47 de 148 | 644 ms |
| FMS | 8 | 562 | 47,7 ± 1,3 | 8,1 s | 200 ms | 73 de 285 | 69 ms |

Todas as decisões certas, inclusive as da planta, tiradas só dos modelos
cifrados. O ct4 e o ct5 mostram o custo do filtro: cada nó guarda quase um
supervisor modular local inteiro.

### 6. Perda, execuções longas, reinício

- **Perda de 5 % e 10 % dos quadros**: todas as decisões certas, ao custo de
  *timeouts* (passo médio de 0,29 a 1,73 s).
- **1000 eventos do planejador** (12 execuções, estoque de 1 passo com
  re-randomização): os 3 715 653 Enc(0) depois do boot foram sorteados **entre
  eventos, nenhum durante um passo** — a execução não tem fim; 101 343 decisões
  conferidas. Por evento, com re-randomização: 21,2, 353,3 e 267,0 ms, dos quais
  6,2, 45,6 e 58,0 ms são o passo. O resto é a reposição: (linhas + células do maior
  nó) × ~1 ms, que o modelo prevê em 16,5, 308 e 213 ms e se mediu em 15,0, 307,7 e
  209,0 ms.
- **Partida**: o maior nó tem 13 / 305 / 190 células (contra 45 / 419 / 45 504 do
  monolítico); levou 0,22 / 0,54 / 1,29 s no docker.

### 7. O que vaza

- **Uma leitura de um nó** ([`docs/exposicao.md`](docs/exposicao.md)): o nó com
  mais estados guarda 29 % (ct2), 73 % (ct3) e 58 % (FMS, dos modulares locais)
  dos estados (antes do filtro: 20 %, 19 %, 10 %); com um componente por nó, 37 %
  no ct3. No monolítico em um nó, 100 % e todos os eventos.
- **Duas leituras** (`scripts/linkability.py`, grupos `reads` e `reads-old`): um
  programa faz o papel de quem lê a memória **inteira** de um nó (células, estoque e
  a chave `z`) e conhece todos os eventos seguintes, e tenta prever as células dos
  passos seguintes. Sem re-randomização prevê 100 %, sempre. Com os Enc(0) derivados
  só de uma catraca de hash (até o protocolo 10) também: 100 %. **Com aleatoriedade
  nova a cada passo (protocolo 11), prevê o passo que já está no estoque e 0 % dos
  seguintes**, em todos os nós. Continua valendo: leituras a cada passo, ou leitura
  contínua, seguem o estado do nó.
- **Tempo** (`scripts/timing.py`): o espalhamento entre eventos do tempo da
  última linha de cada nó é 1,0 a 3,5 vezes o desvio-padrão dentro de um evento
  (0,5 a 22 ms): quem mede muitos passos ainda pode separar alguns eventos. O
  trabalho constante não o elimina.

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
scripts/run-all.sh reads         # quem lê a memória inteira prevê as células seguintes?
scripts/run-all.sh reads-old     # o mesmo sem a aleatoriedade nova (controle)
scripts/run-all.sh audit         # cada nó auditado depois
scripts/run-all.sh cheat         # nós que trapaceiam no passo 3: a auditoria acha
REPEAT=3 scripts/run-all.sh base # cada cenário 3 vezes
scripts/run.sh fms-loc-8                               # um cenário, com os logs ao vivo
python3 scripts/linkability.py results/<data>-reads    # duas leituras
python3 scripts/timing.py results/<data>-base loc      # o tempo por evento
python3 scripts/exposure.py                            # o que um nó expõe
python3 tools/check/check.py                           # confere os localizados sem o UltraDES
tools/ultrades/run.sh                                  # refaz os localizados com o UltraDES
```

---

## Cenários

Treze arquivos em `scenarios/`:

| cenário | o que é |
|---|---|
| `ct2-loc-2`, `ct3-loc-3`, `fms-loc-8` | os localizados, um nó por cluster / máquina |
| `ct2-loc-pl-4`, `ct3-loc-pl-6`, `ct4-loc-pl-8`, `ct5-loc-pl-10`, `fms-loc-pl-8` | **um container por componente da planta**, com ele (cifrado) e os seus controladores; planejador e temporizador dos não controláveis |
| `ct2-mono-1`, `ct3-mono-1` | o monolítico num nó |
| `ct2-lmod-2`, `ct3-lmod-2`, `fms-lmod-7` | os modulares locais, um por nó |

As variações são opções somadas ao nome, por exemplo `scripts/run.sh fms-loc-8+priv+loss10`:

| opção | o que faz |
|---|---|
| `priv` | re-randomização e trabalho constante, estoque de 1 passo |
| `chg`, `all` | só as linhas alteradas; todo evento para todo nó |
| `nK` | os localizados em K nós (de 1 até um por controlador) |
| `dc` | duas threads por unidade da planta, dois processadores por container |
| `lossP` | P % dos quadros perdidos |
| `plan` | 1000 eventos do planejador |
| `reads` | testa quem lê a memória inteira de um nó |

## Parâmetros

| variável | padrão | o que faz |
|---|---|---|
| `DES_PROBLEM` | `cluster_tool_2` | o cabeçalho (`engine/supervisor_data_<problema>.h`) |
| `DES_FAMILY` | `LMOD` | `MONO`, `LMOD`, `LMOD_RED` ou `LOC` (localizados) |
| `DES_SUP_NODES` | `2` | M, o número de nós supervisores (1–16) |
| `DES_NODE_MAP` | por agente / blocos | o nó de cada fator, ex. `1,1,2,2,3` |
| `DES_STEPS`, `DES_SEED` | `0`, `1` | `0`: o traço do cabeçalho; N: o planejador sorteia N eventos |
| `DES_POOL_STEPS` | `0` | passos de Enc(0) sorteados no boot (0 = a execução toda; com re-randomização, 1); depois, reposto entre eventos |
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
│                check/ (check.py: conferência independente em Python puro)
├── src/         des_container_main.cpp (um nó), des_audit.cpp (o auditor)
├── scenarios/   os 13 cenários; as variações são opções do run.sh
├── scripts/     run.sh, run-all.sh, summarize.py, table.py, linkability.py, timing.py,
│                exposure.py, make_keys.py, install-docker-wsl.sh
└── docs/        arquitetura.md, exposicao.md, literatura.md, resultados.md
```

## Versões anteriores

O histórico tem o motor `des_distributed` do `esp32_crypto` usado na dissertação,
até o commit `c35c80c`.
