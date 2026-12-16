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

Tudo em [`docs/resultados/`](docs/resultados/) (139 execuções, uma pasta por
execução, com os logs; 3 repetições por cenário). **Só docker, nada emulado**:
máquina virtual com 4 processadores, Docker 29.9, imagem Ubuntu 26.04 com
mbedTLS 3.6, um processador por container, P-256. As duas placas entram só com
os valores medidos no artigo da T-ASE.

### 1. Correção

**137 execuções (fora as 2 que trapaceiam de propósito), 17 784 passos,
154 548 decisões de eventos controláveis que a planta podia executar: todas
iguais às do supervisor de referência em claro**; 67 364 registros conferidos
pela planta, 7 566 deles assinados. Nas execuções auditadas (ct2, ct3 e FMS, com
re-randomização, com 10 % de perda e com 1000 eventos) o auditor refez cada nó
sem achar desvio; nós compilados para trapacear no passo 3 foram apontados no
passo 3 e na linha certa (`*-cheat`).

### 2. Os controladores localizados (UltraDES)

| problema | monolítico | modular local | localizado (UltraDES) | nós por agente | tempo do UltraDES |
|---|---|---|---|---|---|
| cluster tool, 2 clusters (ct2) | 45 | 10 + 18 | 5 controladores, 18 estados | 2 | 0,1 s |
| cluster tool, 3 clusters (ct3) | 419 | 10 + 167 | 7 controladores, 158 estados | 3 | 45,6 s |
| FMS (SFM) | 45 504 | 327 (7 supervisores) | 16 controladores, 106 estados | 8 | 129,9 s |

Em cada problema, o UltraDES confere que `minimize(G ‖ LOCs)` é isomorfo a
`minimize(monolítico)`. Dos 28 controladores, 12 têm eventos que convergem.

### 3. As duas placas contra o localizado no docker

| problema | implementação | nós | passo | por evento | partida | multiplicações passo / evento |
|---|---|---|---|---|---|---|
| ct2 | duas placas (medido, artigo da T-ASE) | 2 | 1 119,3 ms | 1,36 s | 10,3 s | 8 / 11 |
| ct2 | **localizado, docker** | 1 + 2 | **7,7 ms** | **7,9 ms** | **0,27 s** | 5 / 5,3 |
| ct3 | duas placas (medido, artigo da T-ASE) | 2 | 2 013,1 ms | 2,25 s | 95,6 s | 12 / 15 |
| ct3 | **localizado, docker** | 1 + 3 | **15,6 ms** | **15,9 ms** | **1,15 s** | 6 / 6,3 |
| FMS | duas placas | — | não cabe (45 504 estados) | | | |
| FMS | **localizado, docker** | 1 + 8 | **47,7 ms** | **49,0 ms** | **2,19 s** | 22 / 22,3 |

Por evento, o docker é 172× (ct2) e 142× (ct3) mais rápido que as placas; a
partida, 38× e 83×. Essas razões juntam a máquina (uma multiplicação leva ~1 ms
aqui e 113,6 ms no ESP32-S3) e o método; as multiplicações no caminho crítico
isolam o método: com um controlador por nó, caem de 11 e 15 por evento para
2,3 e 3,3 (FMS: 5,3 com 16 nós).

### 4. Tempo por passo no docker (ms, média ± IC 95 %, 3 execuções)

| problema | supervisores | nós | linhas | passo | por evento |
|---|---|---|---|---|---|
| ct2 | modular local | 2 | 10 | 11,5 ± 2,6 | 11,8 |
| ct2 | **localizado** | 2 | 8 | **7,7 ± 1,5** | 7,9 |
| ct2 | localizado, re-rand. + trabalho constante | 2 | 8 | 9,2 ± 1,5 | 9,4 |
| ct3 | modular local | 2 | 14 | 39,2 ± 9,7 | 39,5 |
| ct3 | **localizado** | 3 | 13 | **15,6 ± 2,9** | 15,9 |
| ct3 | localizado, re-rand. + trabalho constante | 3 | 13 | 25,4 ± 0,9 | 25,8 |
| FMS | modular local | 7 | 52 | 68,8 ± 10,8 | 69,6 |
| FMS | **localizado** | 8 | 39 | **47,7 ± 4,4** | 49,0 |
| FMS | localizado, re-rand. + trabalho constante | 8 | 39 | 47,4 ± 6,6 | 48,5 |

| localizados (ms por passo) | ct2 | ct3 | FMS |
|---|---|---|---|
| 1 nó | 8,6 ± 4,5 | 15,6 ± 3,2 | 38,9 ± 4,6 |
| por agente (2, 3, 8 nós) | 7,8 ± 1,0 | 13,6 ± 2,0 | 46,8 ± 17,8 |
| um por nó (5, 7, 16 nós) | 8,9 ± 2,3 | 15,1 ± 3,5 | 47,7 ± 14,4 |
| por agente, **duas threads por unidade** (`*-dc`) | 5,5 ± 0,6 | 9,6 ± 1,4 | 25,9 ± 5,7 |
| um por nó, duas threads por unidade | 6,8 ± 1,7 | 12,2 ± 0,6 | 30,2 ± 4,7 |
| todo evento para todo nó (`*-all`) | 6,5 ± 1,4 | 12,1 ± 3,1 | 35,9 ± 2,5 |
| só as linhas alteradas (`*-chg`) | 3,4 ± 0,2 | 8,1 ± 2,0 | 13,5 ± 1,2 |

- No docker uma multiplicação leva ~1 ms, então o passo é dominado por somas e
  coordenação; mesmo assim o localizado leva 33 % (ct2), 60 % (ct3) e 30 % (FMS)
  menos que os modulares locais.
- Os 17 containers dividem 4 processadores: mais nós não encurtam o passo aqui,
  embora as multiplicações no caminho crítico caiam (seção 3); em dispositivos
  com um processador cada, é isso que conta.
- Duas threads por unidade: −29 % a −46 %.
- Linhas alteradas: até −72 %, mas a contagem de quadros revela à rede quais nós
  o evento tocou.

### 5. Perda, execuções longas, reinício

- **Perda de 5 % e 10 % dos quadros**: todas as decisões certas, ao custo de
  *timeouts* (passo médio de 0,3 a 1,8 s, contra 8 a 48 ms).
- **1000 eventos do planejador** (12 execuções, estoque de 20 passos): todo
  Enc(0) depois do boot foi sorteado **entre eventos, nenhum durante um passo**
  — a execução não tem fim; 101 343 decisões conferidas.
- **Reinício**: o maior nó tem 9 / 78 / 34 células (contra 45 / 419 / 45 504 do
  monolítico); a partida levou 0,27 / 1,15 / 2,19 s no docker.

### 6. O que vaza

- **Uma leitura de um nó** ([`docs/exposicao.md`](docs/exposicao.md)): o nó com
  mais estados guarda 20 % (ct2), 19 % (ct3) e 10 % (FMS, dos modulares locais)
  dos estados; nas duas placas, 100 % e todos os eventos.
- **Duas leituras** (`scripts/linkability.py`, grupo `reads`): no monolítico
  100 % das células de uma leitura estão na seguinte; nos localizados sem
  re-randomização, 97–100 % (87–100 % cinco passos depois); **com
  re-randomização, 0 %**.
- **Tempo** (`scripts/timing.py`): o espalhamento entre eventos do tempo da
  última linha de cada nó é 1,1 a 4,6 vezes o desvio-padrão dentro de um evento
  (0,7 a 21 ms): quem mede muitos passos ainda pode separar alguns eventos. O
  trabalho constante reduz o espalhamento do ct3 de 13,2 para 2,7 ms.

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
