# Arquitetura: o PHE-SCT em N nós

Este documento explica o protocolo de `engine/des_split.h`: como o controle
supervisório parcialmente homomórfico das duas placas do
[PHE-SCT](https://github.com/lacsed/PHE-SCT) (planta e supervisor, chave
dividida em duas) foi levado a **N nós** — uma planta e M nós supervisores, um
container cada — com as ideias da arquitetura do *TCS Secure Workbench* de
L. V. R. Alves, e o que cada nó aprende. A versão anterior deste repositório
(o motor `des_distributed` do `esp32_crypto`, um container por supervisor do
FMS, cada um com a sua chave) está no ramo `main`, commit `c35c80c`.

---

## 1. Visão geral

```
                    rede Docker "cell" (bridge)  ─  UDP 239.192.7.1:5079
   ┌──────────────┬──────────────┬──────────────┬─────┬──────────────┐
   │ node0        │ node1        │ node2        │ ... │ nodeM        │
   │ PLANTA       │ nó supervisor│ nó supervisor│     │ nó supervisor│
   │ eventos,     │ fatores S0   │ fatores S1   │     │ fatores ...  │
   │ decisões     │ (tabelas +   │ (tabelas +   │     │              │
   │              │  vetor cifr.)│  vetor cifr.)│     │              │
   │ parcela k_0  │ parcela k_1  │ parcela k_2  │     │ parcela k_M  │
   └──────────────┴──────────────┴──────────────┴─────┴──────────────┘
      chave pública conjunta Y = (k_0 + k_1 + ... + k_M) G — ninguém tem a soma
      estrela: todo quadro vai da planta a um nó ou de um nó à planta (AES-256-GCM)
```

- **A planta** (o sequenciador do Lucas) observa os eventos, dispara um
  evento controlável só se os supervisores o permitem e termina a decifração
  das decisões. Não tem as tabelas (no protótipo tem, só como oráculo que
  confere cada decisão).
- **Cada nó supervisor** guarda as tabelas e o vetor cifrado de um ou mais
  **fatores**: o supervisor monolítico sozinho (`MONO`), ou os supervisores
  modulares locais do cabeçalho (`LMOD`, que incorporam a planta local; ou
  `LMOD_RED`, os mesmos reduzidos). Vários fatores no mesmo nó não são
  compostos: cada um tem o seu vetor (o "por que manter vários fatores no
  mesmo ESP" do documento do Lucas). Um nó supervisor **nunca vê um evento nem
  uma decisão**.
- **A chave privada é dividida em N = M + 1 partes**: cada nó sorteia a sua
  parcela no boot e prova (Schnorr) que a conhece; nenhuma decifração acontece
  sem todos.

## 2. Inicialização: chave N-de-N e sessões

1. Cada nó sorteia a sua parcela `k_i` (os nós supervisores a derivam de uma
   semente secreta, para a auditoria) e difunde `KEY`: `Y_i = k_i G`, uma prova
   de Schnorr de que conhece `k_i` (com o número do nó no desafio, para a
   prova não servir a outro nó) e o compromisso de auditoria
   `SHA-256("des_split commit" || nó || semente || tabelas)`. `KEY` é assinado
   com a chave de identidade do nó (cada container só monta a sua, como Docker
   secret; as públicas de todos vêm de outro secret).
2. Quando tem os `KEY` dos N nós, cada nó confere as provas, calcula
   `Y = Σ Y_i` e o resumo da transcrição (`SHA-256` de todos os `KEY`, em ordem).
3. As chaves de sessão planta ↔ nó j são `HMAC(x(k_0 k_j G), "des_split gcm" ||
   direção || resumo)`: só os dois nós calculam o Diffie–Hellman das parcelas,
   e dois nós que viram transcrições diferentes não conseguem conversar (isso
   é a confirmação do acordo, sem rodada extra).
4. Cada nó supervisor cifra o estado inicial dos seus fatores sob `Y` e manda
   as somas do passo 0; a planta obtém as decisões no estado inicial.

Sem a prova de Schnorr, o último nó a publicar poderia mandar `aG − Σ Y_i` e a
chave conjunta seria `aG`, que só ele saberia usar.

## 3. Um passo

Depois que a planta dispara σ (os M nós em paralelo):

| mensagem | sentido | conteúdo |
|---|---|---|
| `READY(k)` | nó → planta | antes do evento: os candidatos do passo k estão prontos |
| `STEP(k)` | planta → cada nó | houve um evento (qual, não diz) |
| `CAND(k)` | nó → planta | para cada fator f, evento e do alfabeto de f e transição q → q' de e: `c_f[q] ⊞ Enc(0)` com o rótulo `(f, e, π_f(q'))`; e `c_f[q] ⊞ Enc(0)` com `(f, ⊥, π_f(q))` para os eventos fora do alfabeto |
| `NEWST(k)` | planta → nó | para cada fator do nó, as células de σ (ou de ⊥), cada uma `⊞ Enc(0)` da planta, em ordem de rótulo |
| `SUMS(k)` | nó → planta | uma soma por linha da qual o nó participa |
| `DEC(k)` | planta → cada nó | o `U` de cada soma total `W_r` |
| `PART(k)` | nó → planta | `D_j = −k_j U`, uma linha por quadro |
| `SIGN(k)` | nó → planta | o registro do passo, assinado |

A planta testa cada linha assim que tem as M partes:
`V + Σ_j D_j − k_0 U` é o ponto no infinito se e só se `W_r` cifra zero.

**Linhas.** Uma linha agrupa os eventos controláveis cujos conjuntos de
habilitação são iguais em todos os fatores; os fatores que os desabilitam (ou
os tornam impossíveis) em algum estado são os seus contribuintes.

- **Um contribuinte**: soma das células dos estados que *permitem* o evento,
  mais um `Enc(0)` preparado antes do evento — cifra 1 se permitido, como no
  PHE-SCT.
- **Vários contribuintes**: cada um soma as células dos estados que *não*
  permitem (o seu **veto**, que cifra 1 se ele proíbe), e cada nó multiplica a
  sua parte por um escalar aleatório `b_j` (da semente): `W_r` cifra
  `Σ_j b_j·(vetos do nó j)`, que é zero se e só se nenhum fator proíbe (a
  menos de probabilidade < 2⁻¹⁹⁰) e, senão, é uniforme. A planta descobre se o
  evento é permitido, não quantos fatores o proíbem — é o mascaramento por ρ
  da Proposição 3 do artigo TAC, feito na origem, por cada nó, como os
  custodiantes que "cegam" do documento do Lucas.

Cada nó soma o conjunto mais curto: o próprio conjunto, ou o complemento, e
então a soma do conjunto é a soma de todas as células do fator menos ela (uma
subtração de pontos). O resultado é o mesmo ponto; só o número de somas muda.

**Trabalho constante.** Toda mensagem de um passo tem o mesmo número de
quadros qualquer que seja σ, e cada nó faz o mesmo trabalho: a planta espera
*todos* os candidatos, re-randomiza *todas* as células e testa *todas* as
linhas.

**Antes do evento.** Como no PHE-SCT, a planta enche o seu reservatório de
`Enc(0)` (um por célula, cada um usado uma vez e apagado) e cada nó prepara
os seus candidatos e os `Enc(0)` das linhas de um contribuinte; a planta
dispara o próximo evento quando tudo está pronto e todas as assinaturas do
passo anterior foram conferidas.

## 4. O que cada nó aprende

| quem lê | estado | eventos | decisões | lógica |
|---|---|---|---|---|
| a rede | não | só os instantes | não | não (quadros cifrados) |
| um nó supervisor | não | não | não | as tabelas dos seus fatores |
| a planta | parte | todos | todas | parte |
| a planta e um nó (conluio) | parte, e o estado dos fatores do nó | todos | todas | as tabelas do nó |

A planta aprende, além das decisões: o número de estados e o **alfabeto de
cada fator** (pelos candidatos ⊥), **quais nós contribuem para cada linha**, e,
para cada fator e evento, o conjunto de estados em que o evento chega, a menos
de uma renomeação dos estados que muda a cada passo. `scripts/leakage.py`
calcula, das tabelas, quantos estados de cada fator têm um conjunto
`In(q)` único (e são, portanto, reconhecidos a cada passo) e quantos eventos
levam a um só estado. Os fatores pequenos (os reduzidos) são inteiramente
reconhecíveis: menos estados custam menos, mas escondem menos. Os candidatos
fictícios da Proposição 2 do artigo TAC se aplicam a cada fator.

Um nó supervisor recebe só células re-randomizadas pela planta (não sabe qual
candidato foi mantido) e o `U` das somas; nunca vê um evento, uma decisão ou
outra parcela.

## 5. Auditoria

Cada nó supervisor tira toda a sua aleatoriedade da semente com que se
comprometeu (parcela, cifração inicial, permutações, `Enc(0)` dos candidatos
e das linhas, escalares `b`) e assina, a cada passo, uma cadeia SHA-256 sobre
as mensagens trocadas com a planta; a planta confere cada assinatura contra o
que recebeu antes de disparar o evento seguinte e imprime as linhas `[audit]`.

Com `DES_AUDIT=1`, a planta guarda a **transcrição** da execução (`run.bin`:
todo quadro que enviou e recebeu, cifrado como na rede) e, depois da execução,
`des_audit` confere cada nó supervisor a partir da semente que ele imprime no
resumo (dada só ao auditor):

1. a semente abre o compromisso do `KEY` do nó (que também prende as suas
   tabelas) e dá a sua parcela;
2. o auditor **vira o nó**: com a semente, a chave conjunta e a chave de
   sessão com a planta (que segue da parcela do nó e da parcela pública da
   planta), alimenta o próprio motor, como nó j, com os quadros que a planta
   lhe mandou, na ordem da transcrição, e compara o que o motor manda — cada
   candidato, soma e parte de decifração, que a semente e as entradas fixam —
   com o que o nó mandou;
3. recalcula a cadeia de cada passo a partir das mensagens trocadas e a
   compara com o registro que o nó assinou, conferindo a assinatura.

Uma diferença em (2) é um desvio, que (3) torna inegável; uma mensagem que a
transcrição não tem é uma lacuna. A planta não consegue adulterar a
transcrição sem ser notada: o registro assinado por cada nó cobre o que ele
mandou e o que recebeu. Num teste, um nó compilado para somar uma cifra de 1
à sua primeira linha no passo 3 (`-DDES_TEST_CHEAT_STEP=3`) foi apontado pelo
auditor nesse passo e nessa soma, com os 29 registros assinados batendo.

## 6. Custo de um passo

Com `n = Σ n_f` células, `R` linhas e M nós:

- **planta, no passo:** n re-randomizações (2 somas de pontos cada) e R testes
  de zero (1 multiplicação e M + 1 somas cada);
- **nó j, no passo:** somar as suas células às linhas (somas de pontos), 2
  multiplicações por linha de vários contribuintes da qual participa, e R
  partes da decifração (1 multiplicação cada — toda linha precisa da parcela
  de todo nó);
- **entre eventos:** a planta sorteia n `Enc(0)`; o nó j, um `Enc(0)` por
  candidato e por linha de um contribuinte. Os nós trabalham em paralelo.

Comparado ao monolítico, o modular local troca `n` (45 → 28, 419 → 177,
4184 → 1671 nos cluster tools de 2, 3 e 4 clusters) e os candidatos
(74 → 76, 972 → 598, 12 630 → 6 860) por M partes por linha e pelas
multiplicações do cegamento.

**Tabela fixa para Y.** `Enc(0) = (sG, sY)`: o mbedTLS guarda uma tabela
pré-calculada para multiplicações por G; para Y não. O motor cria uma cópia da
curva cujo gerador é Y, e a tabela de Y passa a ser guardada também
(`set_grpY`): no PC, `sY` cai de 1,51 para 0,82 ms e um `Enc(0)` de 1,98 para
1,29 ms. Nas placas o ganho depende de `MBEDTLS_ECP_FIXED_POINT_OPTIM` estar
ligado no núcleo do Arduino (os tempos do PHE-SCT sugerem que não está).

## 7. Emulação do ESP32-S3

Com `DES_EMU_MUL_MS=113.6`, `DES_EMU_ADD_MS=8.85` e `DES_PACE_US=1000`, cada
multiplicação escalar e cada soma de pontos **feitas durante um passo** levam
pelo menos o que levam nas placas (P-256, medidos no PHE-SCT: um `Enc(0)`,
227,2 ms, são duas multiplicações; re-randomizar uma célula, 17,7 ms, são
duas somas com as suas leituras e escritas), e os quadros saem com a pausa de
1 ms das placas. O tempo entre eventos roda na velocidade do PC e é convertido
das contagens em `scripts/summarize.py` (`Enc(0)` = 227,2 ms, candidato =
244,9 ms, o valor medido nas placas). A emulação dorme, não gira: nós em
paralelo num laptop não disputam a CPU.

## 8. O que veio do documento do Lucas, e o que não

| ideia (TCS Secure Workbench) | aqui |
|---|---|
| chave conjunta N-de-N gerada pelos próprios nós, prova de posse de Schnorr, acordo sobre a transcrição | sim (§2); o acordo é implícito nas chaves de sessão |
| vários fatores (supervisores locais) no mesmo nó, sem compor | sim (`DES_NODE_MAP`) |
| decisão = soma de vetos, teste de zero distribuído com cegamento | sim, com o cegamento feito por cada nó na sua parte (§3) |
| planejador que consulta a disponibilidade e sorteia um evento factível | sim, como opção (`DES_STEPS`, `DES_SEED`); o padrão continua sendo o traço fixo do cabeçalho |
| cifrar o transporte (AES-256-GCM), sem o evento em claro | sim, com chaves por par de nós (e o evento nunca trafega) |
| cada ESP com a sua planta e os seus supervisores, todos vendo os eventos | **não**: um nó com as tabelas que vê os eventos acompanha o estado em claro; aqui os nós supervisores nunca veem eventos (a garantia do PHE-SCT) |
| localização de supervisores (Cai & Wonham) | não há nos cabeçalhos; usam-se os modulares locais e os reduzidos (Su & Wonham) |
| rotação de chaves por épocas | não (trabalho futuro: exige trocar a chave das células sem decifrá-las) |
| recuperação após queda | não: as parcelas vivem só em RAM; um nó que reinicia para a célula |
