# docker_des: controle supervisório com estado cifrado, distribuído em containers

O protocolo das duas placas do [PHE-SCT](https://github.com/lacsed/PHE-SCT) —
supervisor com o estado sempre cifrado em EC-ElGamal, chave dividida entre a
placa do supervisor e a da planta — levado a **um nó planta e M nós
supervisores**, um container cada, com os **supervisores modulares locais
localizados**: um controlador pequeno por evento controlável, instalado no nó do
componente que executa o evento.

- **o PHE-SCT atual** (até `8214c5b`): a planta manda o evento a cada nó, cifrado
  por uma catraca de hash a partir de uma chave efêmera; no evento as células
  se movem (permutação); uma linha de decisão por evento controlável; os
  Enc(0) num estoque sorteado no boot; NACK depois de duas vezes o intervalo
  entre linhas;
- **generalizado**: quando um evento converge (o que acontece nos controladores
  localizados), as células que se juntam são somadas e os estados que sobram
  recebem Enc(0) novos — a malha fechada continua exatamente a do supervisor;
- **a chave das células do nó j dividida entre a planta e o nó j**: nenhum nó
  decifra sozinho, nem os nós supervisores juntos;
- **eventos locais**: um nó só fica sabendo dos eventos dos seus controladores;
- **re-randomização** (opcional): duas leituras da memória de um nó não têm
  nenhuma cifra em comum;
- **trabalho constante** (opcional): o tempo das linhas não depende do evento;
- **estoque reposto entre eventos**: execuções sem fim e reinício em segundos;
- **auditoria**: cada nó assina um registro de cada passo; o `des_audit` refaz o
  nó a partir da sua semente e aponta qualquer desvio.

O protocolo está em [`docs/arquitetura.md`](docs/arquitetura.md). Os dois
artigos estão em [`artigos/`](artigos/): a revisão para a T-ASE do artigo das
duas placas e o artigo novo, deste repositório.

---

## Resultados

Tudo em [`docs/resultados/`](docs/resultados/) (165 execuções, uma pasta por
execução, com os logs). Máquina: VM com 4 processadores, Docker 29.9, imagem
Ubuntu 26.04 com mbedTLS 3.6, um processador por container, P-256.

### 1. Correção

**165 execuções, 18 840 passos, 164 491 decisões de eventos controláveis que a
planta podia executar: todas iguais às do supervisor de referência em claro**
(o monolítico, ou a conjunção dos modulares locais), e 66 840 registros
assinados conferidos pela planta. Em 6 execuções auditadas (ct2, ct3 e FMS, com
re-randomização, com 10 % de perda e com 1000 eventos) o auditor refez cada nó
sem achar desvio; nós compilados para trapacear no passo 3 foram apontados no
passo 3 e na linha certa (`results/*-cheat`).

### 2. Os controladores localizados

| problema | monolítico | modular local | localizado | nós | situações da malha fechada verificadas |
|---|---|---|---|---|---|
| cluster tool, 2 clusters (ct2) | 45 | 10 + 18 | 7 controladores, 15 estados | 2 | 45 |
| cluster tool, 3 clusters (ct3) | 419 | 10 + 167 | 11 controladores, 45 estados | 3 | 419 |
| FMS (SFM) | — | 327 (7 supervisores) | 16 controladores, 37 estados | 8 | 45 504 |

### 3. Tempo por passo com o custo do ESP32-S3

Tudo emulado em containers (5 execuções cada, média ± IC 95 %), exceto as duas
linhas "medido nas duas placas", que são do artigo da T-ASE. A emulação do
protocolo das duas placas fica 5,3 % (ct2) e 4,5 % (ct3) abaixo do medido nas
placas; a diferença é da ordem do Wi-Fi que os containers não têm. O SFM nunca
rodou nas placas. O tempo **por evento** nas placas (1,36 e 2,25 s) inclui
ainda a conferência da assinatura do registro pela placa da planta entre um
evento e outro (uma verificação de Schnorr, ~0,24 s), que a emulação não cobra:
os tempos daqui são **por passo**, do evento à última decisão.

| problema | supervisores | nós | linhas | passo (ms) | estado inicial do maior nó, nas placas (s) |
|---|---|---|---|---|---|
| ct2 | monolítico, **medido nas duas placas** (artigo da T-ASE, 1 execução) | — | 7 | 1 119,3 | 10,3 |
| ct2 | monolítico num nó (o protocolo das duas placas), emulado | 1 | 7 | 1 059,6 ± 0,4 | 10,2 |
| ct2 | modular local | 2 | 10 | 1 270,7 ± 0,5 | 4,1 |
| ct2 | **localizado** | 2 | 7 | **928,9 ± 0,3** | **2,0** |
| ct2 | localizado, re-rand. + trabalho constante | 2 | 7 | 1 037,8 ± 1,7 | 2,0 |
| ct3 | monolítico, **medido nas duas placas** (artigo da T-ASE, 1 execução) | — | 11 | 2 013,1 | 95,6 |
| ct3 | monolítico num nó (o protocolo das duas placas), emulado | 1 | 11 | 1 921,9 ± 1,6 | 95,2 |
| ct3 | modular local | 2 | 14 | 1 726,5 ± 0,9 | 37,9 |
| ct3 | **localizado** | 3 | 11 | **1 384,5 ± 0,3** | **5,2** |
| ct3 | localizado, re-rand. + trabalho constante | 3 | 11 | 1 513,7 ± 0,7 | 5,2 |
| FMS | modular local | 7 | 52 | 6 054,4 ± 0,7 | 37,3 |
| FMS | **localizado** | 8 | 16 | **1 952,4 ± 0,3** | **3,4** |
| FMS | localizado, re-rand. + trabalho constante | 8 | 16 | 1 988,2 ± 0,4 | 3,4 |

- Na mesma emulação, o localizado é **12 % (ct2) e 28 % (ct3) mais rápido que o
  protocolo das duas placas** (17 % e 31 % abaixo do medido nas placas, mas essa
  comparação mistura emulação e medida), e
  **3× mais rápido que o modular local no FMS** (uma linha por evento, não por
  supervisor e evento: 16 contra 52).
- A planta testa todas as linhas em série e é o gargalo: distribuir encurta o
  passo até ela (FMS: 2 226,0 ms em 1 nó, 1 954,7 em 2, 1 952,7 em 8).
- **Linhas alteradas** (`DES_CHANGED_ROWS=1`): 265, 450 e 312 ms por passo
  (−72 % a −84 %), mas a contagem de quadros revela à rede quais nós o evento tocou.
- **Eventos para todos** custa o mesmo que eventos locais: saber menos é de graça.

### 4. Perda, execuções longas, reinício

- **Perda de 5 % e 10 % dos quadros**: todas as decisões certas, ao custo de
  *timeouts* (passo médio de 0,3 a 1,4 s no PC, contra 7 a 18 ms).
- **1000 eventos do planejador** (12 execuções, estoque de 20 passos): todo
  Enc(0) depois do boot foi sorteado **entre eventos, nenhum durante um passo**
  — a execução não tem fim; 101 343 decisões conferidas.
- **Reinício**: o estado inicial do maior nó leva 2,0 / 5,2 / 3,4 s nas placas,
  contra 10,2 / 95,2 s do monolítico (e 950 s do ct4).

### 5. O que vaza

- **Uma leitura de um nó** ([`docs/exposicao.md`](docs/exposicao.md)): o maior
  nó guarda 20 % (ct2), 5 % (ct3) e 5 % (FMS) dos estados e fica sabendo do evento
  em 16/28, 34/44 e 28/44 passos do traço; nas duas placas, 100 % e todos.
- **Duas leituras** (`scripts/linkability.py`, grupo `reads`): no monolítico
  100 % das células de uma leitura estão na outra; nos localizados sem
  re-randomização, 82–100 %; **com re-randomização, 0 %**.
- **Tempo** (`scripts/timing.py`): o momento da última linha de cada nó varia
  entre eventos 1–3 ms na maioria dos nós (39 ms no máximo), contra linhas que
  chegam 0,13–1,06 s depois do evento: o tempo não separa eventos.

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
scripts/run-all.sh emu           # com o custo do ESP32-S3 nos passos
scripts/run-all.sh options       # linhas alteradas; eventos para todos
scripts/run-all.sh scale         # os localizados em 1 a 8 nós
scripts/run-all.sh loss          # perda de quadros
scripts/run-all.sh plan          # 1000 eventos do planejador, estoque reposto
scripts/run-all.sh reads         # impressões das células: duas leituras se casam?
scripts/run-all.sh audit         # cada nó auditado depois
scripts/run-all.sh cheat         # nós que trapaceiam no passo 3: a auditoria acha
REPEAT=5 scripts/run-all.sh emu  # cada cenário 5 vezes
scripts/run.sh scenarios/fms-loc-8.env                 # um cenário, com os logs ao vivo
python3 scripts/linkability.py results/<data>-reads    # duas leituras
python3 scripts/timing.py results/<data>-emu loc       # o tempo por evento
python3 scripts/exposure.py                            # o que um nó expõe
python3 tools/localize.py                              # refaz os controladores localizados
```

---

## Cenários

| cenário | o que é |
|---|---|
| `{ct2,ct3}-mono-1` | o monolítico num nó: o protocolo das duas placas |
| `ct2-lmod-2`, `ct3-lmod-2`, `fms-lmod-7` | os modulares locais, um por nó |
| `ct2-loc-2`, `ct3-loc-3`, `fms-loc-8` | os localizados, um nó por cluster / máquina |
| `*-priv` | com re-randomização e trabalho constante |
| `emu-*` | com o custo do ESP32-S3 |
| `emu-*-chg`, `emu-*-all` | linhas alteradas; todo evento para todo nó |
| `emu-{ct2,ct3,fms}-loc-{1,2,4}` | os localizados em menos nós |
| `loss*-*` | perda de quadros |
| `plan-*` | 1000 eventos do planejador, estoque de 20 passos |
| `reads-*` | impressões das células depois de cada passo |

## Parâmetros

| variável | padrão | o que faz |
|---|---|---|
| `DES_PROBLEM` | `cluster_tool_2` | o cabeçalho (`engine/supervisor_data_<problema>.h`) |
| `DES_FAMILY` | `LMOD` | `MONO`, `LMOD`, `LMOD_RED` ou `LOC` (localizados) |
| `DES_SUP_NODES` | `2` | M, o número de nós supervisores (1–8) |
| `DES_NODE_MAP` | por agente / blocos | o nó de cada fator, ex. `1,1,2,2,3` |
| `DES_STEPS`, `DES_SEED` | `0`, `1` | `0`: o traço do cabeçalho; N: o planejador sorteia N eventos |
| `DES_POOL_STEPS` | `0` | passos de Enc(0) sorteados no boot (0 = a execução toda); depois, reposto entre eventos |
| `DES_RERAND` | `0` | `1`: toda célula re-randomizada a cada passo |
| `DES_CONSTWORK` | `0` | `1`: as mesmas somas de pontos a cada passo |
| `DES_CHANGED_ROWS` | `0` | `1`: só as linhas dos controladores que o evento moveu |
| `DES_LOCAL_EVENTS` | `1` | `0`: todo nó recebe todo evento |
| `DES_EMU_MUL_MS` etc. | `0` | custo do ESP32-S3 por operação (ver `docs/arquitetura.md` §8) |
| `DES_LOSS_PCT` | `0` | porcentagem dos quadros recebidos descartada |
| `DES_AUDIT` | `0` | `1`: a planta grava a transcrição e o `des_audit` confere cada nó |
| `DES_DUMP` | `0` | `1`: cada nó imprime uma impressão das suas células (teste de leituras) |

## Estrutura

```
docker_des/
├── engine/      des_split.h (o protocolo), des_transport.h, os cabeçalhos dos supervisores
│                e os supervisor_loc_*.h gerados; UPSTREAM.md diz de onde vem cada um
├── tools/       des.py, models.py, localize.py: síntese, localização e verificação (Python puro)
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
