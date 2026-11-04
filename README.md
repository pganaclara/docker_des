# docker_des: controle supervisório parcialmente homomórfico em N containers

O protocolo das duas placas do [PHE-SCT](https://github.com/lacsed/PHE-SCT) —
supervisor com o estado sempre cifrado em EC-ElGamal, chave privada dividida
entre a placa da planta e a do supervisor — levado a **N nós**, um container
cada, com as ideias da arquitetura do *TCS Secure Workbench* de L. V. R. Alves:

- **um nó planta** (o sequenciador): observa os eventos, dispara um evento
  controlável só se os supervisores o permitem e termina a decifração das
  decisões;
- **M nós supervisores**, cada um com as tabelas e o vetor cifrado de um ou mais
  **fatores**: o supervisor monolítico sozinho, ou os supervisores modulares
  locais do cabeçalho UltraDES, cada fator com o seu vetor (sem compô-los);
- **chave dividida em N = M + 1 partes**, gerada pelos próprios nós (cada um
  prova que conhece a sua parcela): nenhum nó decifra nada sozinho, nem os M
  nós supervisores juntos;
- uma decisão é a **soma dos vetos** dos fatores, **cegada** por cada nó, para a
  planta saber se o evento é permitido e não quantos fatores o proíbem;
- quadros cifrados com **AES-256-GCM** sob chaves de sessão por par de nós.

Um nó supervisor **nunca vê um evento nem uma decisão**; a planta nunca vê as
tabelas. Cada nó supervisor assina a cada passo um registro das mensagens, que
a planta confere. O protocolo está em [`docs/arquitetura.md`](docs/arquitetura.md).

> A versão anterior deste repositório — o motor `des_distributed` do
> `esp32_crypto`, um container por supervisor do FMS, cada um com a sua chave,
> usada na dissertação — continua no ramo `main` (commit `c35c80c`).

---

## Resultados

Os números vêm de `scripts/run-all.sh` num laptop (WSL 2, Docker 29.8, 8
processadores lógicos, um CPU por container, P-256) e das tabelas dos
cabeçalhos (`scripts/leakage.py`, `scripts/coverage.py`). As execuções de
referência estão em [`docs/resultados/`](docs/resultados/README.md).

### 1. Correção e auditoria

- **89 execuções de 43 cenários, 5 732 passos, 72 550 decisões de eventos
  controláveis: todas iguais ao oráculo em claro**, e os 20 108 registros
  assinados pelos nós supervisores conferidos pela planta.
- **Planejador** (`DES_STEPS`): 1 000 passos do cluster tool de 2 clusters
  visitaram 44 dos 45 estados da malha fechada; 500 passos do de 3 clusters,
  200 dos 419; 500 passos do FMS, 431 estados da conjunção dos modulares locais
  (316 com os reduzidos). Os traços fixos dos cabeçalhos visitam bem menos
  (22 dos 45 no ct2).
- **Perda de quadros:** com 5 % e 10 % dos quadros recebidos descartados, o ct2
  em 2 nós e o FMS em 7 terminaram todos os passos com as decisões certas,
  depois de 50, 84 e 677 reenvios; cada quadro perdido custa um *timeout*.
- **Auditoria** (`scripts/run-all.sh audit`): em 6 execuções (ct2 monolítico e
  modular local, ct3 modular local, FMS modular local e reduzido em 7 nós, ct2
  com 5 % de perda), `des_audit` refez cada nó supervisor a partir da sua
  semente e da transcrição da planta: **todos os passos conferidos inteiros,
  nenhum desvio**. Um nó compilado para trapacear no passo 3 foi apontado nesse
  passo e nessa soma, com os seus registros assinados batendo.

### 2. Tempo por passo neste computador

Média sobre os passos de três execuções (uma no ct4); o tempo entre eventos é
o da preparação (a planta sorteia os seus `Enc(0)` e os nós preparam os
candidatos, em paralelo), medido aqui e estimado para o ESP32-S3 pelas
contagens da execução:

| problema | supervisores | nós | passo (ms) | entre eventos aqui (s) | entre eventos no ESP32-S3 (s) |
|---|---|---|---|---|---|
| ct2 | monolítico | 1 | 22,5 | 0,07 | 19,7 |
| ct2 | modular local | 1 | 28,5 | 0,07 | 19,5 |
| ct2 | modular local | 2 | 36,9 | 0,07 | 12,9 |
| ct2 | reduzidos | 2 | 19,2 | 0,03 | 7,8 |
| ct3 | monolítico | 1 | 124,6 | 0,91 | 240,5 |
| ct3 | modular local | 1 | 97,0 | 0,55 | 148,3 |
| ct3 | modular local | 2 | 100,1 | 0,57 | 141,7 |
| ct3 | reduzidos | 2 | 68,5 | 0,37 | 89,2 |
| ct4 | monolítico | 1 | 1 273,0 | 11,56 | 3 096,5 |
| ct4 | modular local | 1 | 811,7 | 6,18 | 1 682,7 |
| ct4 | modular local | 2 | 858,7 | 6,71 | 1 676,1 |
| ct4 | reduzidos | 2 | 561,6 | 4,41 | 1 037,7 |
| FMS | modular local | 1 | 189,9 | 1,16 | 315,1 |
| FMS | modular local | 7 | 240,1 | 1,09 | 176,3 |
| FMS | reduzidos | 1 | 71,4 | 0,33 | 86,6 |
| FMS | reduzidos | 7 | 127,8 | 0,25 | 33,5 |

O modular local encurta o passo onde o monolítico tem muito mais estados que a
soma dos fatores (−22 % no ct3, −36 % no ct4: a planta re-randomiza 1 671
células em vez de 4 184) e quase reduz a preparação à metade; no ct2 ele
alonga o passo (22,5 → 28,5 ms), porque as 3 linhas de vários fatores custam 2
multiplicações por nó e a decifração uma rodada a mais. Os tempos variam até
um terço entre execuções: o laptop divide os processadores entre os containers
e muda de frequência. A emulação do ESP32-S3 (abaixo) não tem essa variação.

### 3. Com o custo do ESP32-S3 nos passos

Com `DES_EMU_MUL_MS=113.6`, `DES_EMU_ADD_MS=8.85` e `DES_PACE_US=1000`
(`scenarios/emu-*`), comparado às duas placas do PHE-SCT:

| problema | supervisores | nós | passo emulado (s) | passo nas placas (s) | entre eventos estimado (s) | nas placas (s) |
|---|---|---|---|---|---|---|
| ct2 | monolítico | 1 | 2,13 | 2,06 | 19,7 | 19,7 |
| ct2 | modular local | 2 | 2,81 | — | 12,9 | — |
| ct3 | monolítico | 1 | 10,93 | 10,86 | 240,5 | 240,9 |
| ct3 | modular local | 2 | 9,39 | — | 141,7 | — |
| ct4 | monolítico | 1 | — | 116,4 | 3 096,5 | 3 101,0 |
| ct4 | modular local | 2 | 79,2 (10 passos do planejador) | — | 1 676,1 | — |
| FMS | reduzidos | 7 | 6,25 | — | 33,5 | — |

A emulação reproduz as placas em 3,7 % (ct2) e 0,7 % (ct3) no passo, e a
estimativa entre eventos bate com o medido (19,7; 240,9; 3 101,0 s). Nas
placas, portanto, o modular local levaria o ct4 de 116 para 79 s por passo e
de 52 para 28 min de preparação.

### 4. FMS em 1 a 7 nós supervisores

| nós | fatores por nó | passo aqui (ms, 3 execuções) | passo no ESP32-S3 (s) | entre eventos no ESP32-S3 (s) |
|---|---|---|---|---|
| 1 | S0–S6 | 189,9 | 19,53 | 315,1 |
| 2 | S0–S3 · S4–S6 | 176,7 | 17,88 | 257,1 |
| 3 | S0–S2 · S3–S4 · S5–S6 | 169,9 | 16,74 | 216,7 |
| 4 | S0–S1 · S2–S3 · S4–S5 · S6 | 186,3 | 15,57 | 176,3 |
| 5 | S0–S1 · S2 · S3–S4 · S5 · S6 | 194,9 | 15,79 | 176,3 |
| 6 | S0–S1 · S2 · S3 · S4 · S5 · S6 | 214,8 | 15,92 | 176,3 |
| 7 | um por nó | 240,1 | 16,25 | 176,3 |

Com o custo das placas, distribuir encurta o passo até 4 nós (19,5 → 15,6 s:
os nós somam as células novas em paralelo) e depois o alonga um pouco (cada nó
manda a sua parte da decifração de cada linha, e a planta a soma); a
preparação cai de 315 para 176 s e para aí, limitada pelo S6 (164 estados, 717
candidatos). No laptop, oito containers dividem oito processadores lógicos e a
criptografia, ~70 vezes mais rápida, pesa menos que a coordenação.

### 5. O que a planta aprende

Estados que a planta reconhece a cada passo sob a renomeação (conjunto
`In(q)` único no fator), das tabelas:

| problema | monolítico | modular local | reduzidos |
|---|---|---|---|
| ct2 | 41 de 45 | 24 de 28 | 9 de 9 |
| ct3 | 251 de 419 | 125 de 177 | 67 de 78 |
| ct4 | 1 680 de 4 184 | 807 de 1 671 | 575 de 805 |
| FMS | — | 245 de 327 | 37 de 37 |

Os fatores reduzidos são reconhecíveis por inteiro: menos estados custam
menos, mas escondem menos. A planta também aprende o alfabeto de cada fator e
quais nós contribuem para cada linha.

---

## Início rápido (Windows + WSL 2)

**1. Clone dentro do WSL**, no sistema de arquivos Linux (`~/`), não em `/mnt/c`:

```bash
cd ~
git clone https://github.com/pganaclara/docker_des.git
cd docker_des
```

**2. Instale o Docker Engine no WSL** (Ubuntu), se ainda não tiver:

```bash
bash scripts/install-docker-wsl.sh
```

**3. Rode a suíte principal:**

```bash
scripts/run-all.sh
```

O script cria as chaves de identidade dos nós se elas não existirem
(`scripts/make_keys.py` → `secrets/`), constrói a imagem (um binário por
cabeçalho) e roda cada cenário, um depois do outro. No fim imprime a tabela
(`tabela.md`). Tudo fica em `results/<data>-<grupo>/`.

Outros grupos:

```bash
scripts/run-all.sh fms              # FMS em 1 a 7 nós supervisores
scripts/run-all.sh emu              # com o custo do ESP32-S3 emulado nos passos
scripts/run-all.sh loss             # perda de quadros (5 e 10 %)
scripts/run-all.sh plan             # o planejador: 500-1000 passos sorteados
scripts/run-all.sh audit            # execuções auditadas: cada nó refeito da sua semente
REPEAT=3 scripts/run-all.sh fms     # cada cenário 3 vezes
scripts/run.sh scenarios/fms-lmod-7.env           # um cenário, com os logs ao vivo
DES_AUDIT=1 scripts/run.sh scenarios/ct2-lmod-2.env     # um cenário, e a auditoria de cada nó
DES_STEPS=200 scripts/run.sh scenarios/ct2-lmod-2.env   # qualquer variável sobrepõe a do cenário
python3 scripts/leakage.py          # tamanho e vazamento, das tabelas
python3 scripts/coverage.py fms LMOD 500 17       # estados visitados por um traço ou pelo planejador
```

---

## Cenários

| cenário | problema | supervisores | nós supervisores |
|---|---|---|---|
| `sf-mono-1` | pequena fábrica | monolítico | 1 |
| `esf-lmod-2` | pequena fábrica estendida | 2 modulares locais | 2 |
| `ct{2,3,4}-mono-1` | cluster tool linear com 2, 3, 4 clusters | monolítico (45, 419, 4184 estados) | 1 — as duas placas do PHE-SCT |
| `ct{2,3,4}-lmod-1` | idem | 2 modulares locais (10 + 18, 10 + 167, 10 + 1661) | 1 |
| `ct{2,3,4}-lmod-2` | idem | 2 modulares locais | 2 |
| `ct{2,3,4}-red-2` | idem | 2 modulares locais reduzidos (3 + 6, 3 + 75, 3 + 802) | 2 |
| `fms-lmod-{1..7}` | FMS | 7 modulares locais (327 estados) | 1 a 7, em blocos contíguos |
| `fms-red-{1,7}` | FMS | 7 modulares locais reduzidos (37 estados) | 1 ou 7 |
| `emu-*` | os mesmos | | com o custo do ESP32-S3 nos passos |
| `loss*-*` | ct2, FMS | | com perda de quadros |
| `plan-*` | ct2, ct3, FMS | | 500-1000 passos do planejador |

O FMS não tem supervisor monolítico no cabeçalho: ele não cabe na flash de um
ESP32, e o protocolo cifra um estado por célula.

---

## O que sai de uma execução

```
results/20261104-130102-fms-lmod-7/
├── node0.log … node7.log   log completo de cada container (node0 = planta)
├── node0.exit …            código de saída (0 ok, 1 decisão errada, 2 parada, 3 configuração, 4 watchdog)
├── scenario.env            as variáveis usadas
├── BUILD_INFO              versões dentro da imagem
├── summary.md              resumo e verificações
└── summary.json            o mesmo, para análise
```

Cada nó imprime por último uma linha `@@RESULT {json}` com os seus contadores:
tempos do passo e das partes, operações (multiplicações e somas de pontos,
entre eventos e nos passos), quadros, reenvios, registros conferidos.

---

## Parâmetros

No arquivo de cenário (ou no ambiente):

| variável | padrão | o que faz |
|---|---|---|
| `DES_PROBLEM` | `cluster_tool_2` | o cabeçalho (`engine/supervisor_data_<problema>.h`) |
| `DES_FAMILY` | `LMOD` | `MONO`, `LMOD` ou `LMOD_RED` |
| `DES_SUP_NODES` | `2` | M, o número de nós supervisores (1–8) |
| `DES_NODE_MAP` | blocos | o nó de cada fator, ex. `1,1,2,2,3,3,4` |
| `DES_STEPS` | `0` | `0`: o traço do cabeçalho; N: o planejador sorteia N passos |
| `DES_SEED` | `1` | a semente do planejador |
| `DES_EMU_MUL_MS` | `0` | custo de uma multiplicação escalar emulado nos passos (ESP32-S3: `113.6`) |
| `DES_EMU_ADD_MS` | `0` | custo de uma soma de pontos emulado nos passos (ESP32-S3: `8.85`) |
| `DES_PACE_US` | `200` | pausa após cada quadro (ESP32: `1000`) |
| `DES_LOSS_PCT` | `0` | porcentagem dos quadros recebidos descartada de propósito |
| `DES_AUDIT` | `0` | `1`: a planta guarda a transcrição (`run.bin`) e o `des_audit` confere cada nó (`audit_nodeK.txt`) |
| `DES_CPUS` | `1.0` | CPUs por container |
| `DES_LINGER_MS` | `5000` | quanto o nó ainda responde depois de terminar |
| `DES_RUN_TIMEOUT_S` | `7200` | *watchdog* |

---

## Estrutura

```
docker_des/
├── engine/
│   ├── des_split.h              o protocolo em N nós (generalização do des_split do PHE-SCT)
│   ├── des_transport.h          UDP/IP multicast (RFC 1112), cópia do PHE-SCT
│   ├── supervisor_data_*.h      os supervisores, cópias do esp32_crypto (UltraDES)
│   └── UPSTREAM.md, SHA256SUMS  de onde vem cada arquivo
├── src/
│   ├── des_container_main.cpp   ponto de entrada: implantação, chave, emulação, transcrição, @@RESULT
│   └── des_audit.cpp            o auditor: refaz um nó supervisor a partir da sua semente
├── docker/entrypoint.sh         escolhe o binário do problema
├── Dockerfile, compose.yaml     um nó e um auditor por cabeçalho; node0 (planta) .. node8
├── scenarios/*.env              os cenários
├── scripts/
│   ├── make_keys.py             chaves de identidade dos nós (Docker secrets)
│   ├── run.sh, run-all.sh       um cenário; grupos de cenários
│   ├── summarize.py, table.py   resumo de uma execução; tabela de um grupo
│   ├── leakage.py               tamanho e vazamento, das tabelas
│   ├── coverage.py              estados visitados por um traço ou pelo planejador
│   └── install-docker-wsl.sh    Docker Engine no WSL 2
└── docs/
    ├── arquitetura.md           o protocolo, o que cada nó aprende, a emulação
    ├── literatura.md            revisão de literatura (containers em controle industrial)
    └── resultados/              as execuções de referência
```

---

## Relação com o PHE-SCT e o `esp32_crypto`

| | PHE-SCT (`des_split`) | `docker_des` (este) |
|---|---|---|
| nós | 2 placas ESP32-S3: planta e supervisor | 1 planta e 1–8 nós supervisores, containers |
| supervisores | monolítico | monolítico, modulares locais ou reduzidos, vários fatores por nó |
| chave | dividida em 2 | dividida em N |
| decisões | soma dos estados que permitem, + `Enc(0)` | idem com um fator; soma de vetos cegada com vários |
| quadros | autenticados (HMAC-SHA256) | cifrados e autenticados (AES-256-GCM) |
| `Enc(0)` | `sG` com tabela, `sY` sem | as duas com tabela |
| auditoria | registro assinado + `audit.py` (gravação da rede) | registro assinado por nó + `des_audit` (transcrição da planta) |
| plataforma | ESP32-S3, Wi-Fi | Linux, rede Docker; o motor mantém a camada do Arduino, mas não foi testado nas placas |
