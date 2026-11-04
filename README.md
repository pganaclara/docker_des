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

Os números vêm de `scripts/run-all.sh` neste computador (WSL 2, Docker 29.8,
8 CPUs, um CPU por container) e das tabelas dos cabeçalhos
(`scripts/leakage.py`). Em toda execução, **toda decisão coincidiu com o
oráculo em claro** e todo passo foi assinado por todos os nós supervisores e
conferido pela planta.

RESULTADOS_AQUI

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
REPEAT=3 scripts/run-all.sh fms     # cada cenário 3 vezes
scripts/run.sh scenarios/fms-lmod-7.env           # um cenário, com os logs ao vivo
DES_STEPS=200 scripts/run.sh scenarios/ct2-lmod-2.env   # qualquer variável sobrepõe a do cenário
python3 scripts/leakage.py          # custo e vazamento, das tabelas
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
├── src/des_container_main.cpp   ponto de entrada: implantação, chave, emulação, @@RESULT
├── docker/entrypoint.sh         escolhe o binário do problema
├── Dockerfile, compose.yaml     um binário por cabeçalho; node0 (planta) .. node8
├── scenarios/*.env              os cenários
├── scripts/
│   ├── make_keys.py             chaves de identidade dos nós (Docker secrets)
│   ├── run.sh, run-all.sh       um cenário; grupos de cenários
│   ├── summarize.py, table.py   resumo de uma execução; tabela de um grupo
│   ├── leakage.py               custo e vazamento, das tabelas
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
| auditoria | registro assinado + `audit.py` | registro assinado por nó (o `audit.py` ainda não foi adaptado) |
| plataforma | ESP32-S3, Wi-Fi | Linux, rede Docker; o motor mantém a camada do Arduino, mas não foi testado nas placas |
