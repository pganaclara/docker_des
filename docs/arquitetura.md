# Arquitetura: o PHE-SCT em N nós com os modulares locais localizados (protocolo 10)

Este documento explica `engine/des_split.h` e `tools/`: como o controle
supervisório parcialmente homomórfico das duas placas do
[PHE-SCT](https://github.com/lacsed/PHE-SCT) (até o commit `8214c5b`) foi
levado a **um nó planta e M nós supervisores**, um container cada, com os
**supervisores modulares locais localizados**: um controlador pequeno por
evento controlável, instalado no nó do componente que executa o evento.

As versões anteriores estão no histórico do ramo (`git log`): o protocolo 7
(commits `e5768e8`, `1d9f6f5`: candidatos para toda transição, chave N-de-N) e o
motor `des_distributed` do `esp32_crypto` (até `c35c80c`), usado na dissertação.

---

## 1. Visão geral

```
                 rede Docker "cell" (bridge) ─ UDP multicast 239.192.7.1:5079
   ┌──────────────┬────────────────┬────────────────┬─────┬────────────────┐
   │ node0        │ node1          │ node2          │ ... │ nodeM          │
   │ PLANTA       │ agente 1       │ agente 2       │     │ agente M       │
   │ eventos,     │ LOC_α dos      │ LOC_α dos      │     │                │
   │ decisões     │ eventos do     │ eventos do     │     │                │
   │              │ seu componente │ seu componente │     │                │
   │ parcela k_0  │ parcela k_1    │ parcela k_2    │     │ parcela k_M    │
   └──────────────┴────────────────┴────────────────┴─────┴────────────────┘
     as células do nó j cifradas sob (k_0 + k_j) G: só a planta e o nó j juntos
     estrela: todo quadro vai da planta a um nó ou volta (AES-256-GCM, 1400 bytes)
```

| PHE-SCT (duas placas) | aqui |
|---|---|
| uma placa supervisor com o monolítico | M nós, cada um com os controladores localizados de um ou mais componentes (ou, para comparar, o monolítico ou os modulares locais) |
| chave dividida entre as duas placas | a chave das células do nó j dividida entre a planta e o nó j |
| a placa supervisor recebe todo evento | o nó j recebe o evento só se está no alfabeto dos seus controladores; senão, "nenhum" (o mesmo quadro) |
| o evento é uma permutação das células (evento injetivo) | permutação quando injetivo; quando converge, soma das células que se juntam e Enc(0) novos para o déficit |
| uma linha por evento controlável | uma linha por controlador localizado (o seu evento) |
| estoque de Enc(0) no boot, para o traço | estoque no boot para K passos, reposto entre eventos: execuções sem fim |
| células só se movem: duas leituras se casam | re-randomização opcional de toda célula a cada passo |
| — | trabalho constante opcional: as mesmas somas de pontos qualquer que seja o evento |

## 2. Os controladores localizados (`tools/`)

`tools/localize.py` (Python puro, sem UltraDES):

1. reconstrói as plantas e especificações do notebook do PHE-SCT
   (`tools/models.py`) e sintetiza os supervisores modulares locais
   `S_j = SupC(G_j || E_j, G_j)` (`tools/des.py`); confere que os tamanhos são
   os dos cabeçalhos do UltraDES (ct2: 10 + 18; ct3: 10 + 167; FMS: 327 no total);
2. localiza cada `S_j` para cada evento controlável que ele desabilita em algum
   estado (Cai & Wonham 2010): uma congruência de controle, calculada de forma
   gulosa como no `supreduce` (Su & Wonham 2004), com a consistência de marcação;
3. compõe, para cada evento α, os `LOC_{j,α}` de todos os j e reduz o produto
   por uma congruência que não mistura estados onde α está definido com estados
   onde não está: **um controlador por evento controlável**;
4. **verifica a malha fechada**: explora o produto da planta, do supervisor de
   referência (o monolítico nos cluster tools, a conjunção dos modulares locais
   no FMS) e de todos os `LOC_α`, e confere em cada situação alcançável que um
   evento é possível numa malha se e só se é na outra, e que todo controlador
   cujo alfabeto tem um evento da malha fechada o define;
5. escreve `engine/supervisor_loc_<problema>.h`: os controladores no formato
   `SupDesc` dos cabeçalhos, o evento de cada um, o agente (componente) dele, e
   os componentes da planta (para a planta saber o que pode fazer).

| problema | monolítico | modular local | localizado | nós (agentes) | situações verificadas |
|---|---|---|---|---|---|
| ct2 | 45 | 10 + 18 | 7 controladores, 15 estados | 2 (clusters) | 45 |
| ct3 | 419 | 10 + 167 | 11 controladores, 45 estados | 3 (clusters) | 419 |
| FMS | — | 327 (7) | 16 controladores, 37 estados | 8 (máquinas) | 45 504 |

O resultado é determinístico (os cabeçalhos saem iguais byte a byte).
Dos 34 controladores, 4 têm eventos que convergem (todos no ct3), com déficits
de 1 a 4; os do ct2 e do FMS são permutações.

## 3. Chaves e inicialização

1. Cada nó sorteia a sua parcela `k_i` (os nós supervisores a derivam de uma
   semente secreta, para a auditoria) e difunde `KEY`: `Y_i = k_i G`, uma prova
   de Schnorr, o compromisso de auditoria
   `SHA-256("des_split commit" || nó || semente || tabelas)` e, nos nós
   supervisores, a chave efêmera `E_j = e_j G`. `KEY` é assinado com a chave de
   identidade do nó (Docker secret, uma por container).
2. Com os `KEY` de todos: o resumo da transcrição; para cada par planta–nó j,
   as chaves de sessão AES-256-GCM (de `x(k_0 k_j G)` e do resumo) e a primeira
   chave de eventos `K_{j,1} = HMAC(x(e_j k_0 G), "des_split event" || resumo || j)`;
   o nó apaga `e_j` em seguida.
3. O nó j cifra o estado inicial dos seus controladores sob `Y_0 + Y_j`, a
   partir da semente, deriva `z_0` e **apaga a semente**; manda as linhas do
   passo 0; sorteia o estoque dos primeiros K passos e manda `READY(1)`.

## 4. Um passo

| mensagem | sentido | conteúdo |
|---|---|---|
| `STEP(k)` | planta → cada nó | o código do evento (ou "nenhum") XOR `HMAC(K_{j,k}, "event")`; depois os dois lados fazem `K_{j,k+1} = HMAC(K_{j,k}, "next")` |
| `DECS(k)` | nó → planta | uma linha por quadro: `(r, U, V, D_j = -k_j U)`, onde `(U, V)` = soma das células dos estados que permitem o evento da linha ⊞ Enc(0) |
| `SIGN(k)` | nó → planta | `h_k = SHA-256(h_{k-1} || k || evento cifrado || H(linhas))`, assinado |
| `READY(k+1)` | nó → planta | o estoque do passo seguinte está pronto |
| `NACK` | planta → nó | as linhas que faltam (depois de 2 × o intervalo entre linhas + 300 ms) |

O nó, ao receber `STEP(k)`: decifra o código; se for um evento do seu
alfabeto, atualiza o vetor de cada controlador que o tem (soma das células que
convergem, células "de volta", Enc(0) do estoque para o déficit); com trabalho
constante, completa com somas fictícias até o máximo do nó; com
re-randomização, soma um Enc(0) a toda célula; manda as linhas, uma por
quadro, e a assinatura. A planta testa cada linha assim que chega,
`V + D_j - k_0 U = O?`, e decide.

**Linhas alteradas** (`DES_CHANGED_ROWS=1`): o nó manda só as linhas dos
controladores que o evento moveu (as outras decisões não mudam). Menos linhas,
mas a contagem de quadros revela à rede quais nós o evento tocou.

**Eventos para todos** (`DES_LOCAL_EVENTS=0`): todo nó recebe todo evento, como
a placa supervisor do PHE-SCT. Serve para comparar.

## 5. O estoque de Enc(0)

Por passo, o nó j precisa de um Enc(0) por linha, do maior déficit de um evento
nos seus controladores e, com re-randomização, de um por célula. Os do passo k
vêm de `z_k`, com `z_{k+1} = HMAC(z_k, "next")` assim que o pacote do passo k
fica pronto. No boot o nó sorteia os pacotes dos primeiros `DES_POOL_STEPS`
passos (0 = a execução toda); entre eventos repõe o estoque até ter de novo
`DES_POOL_STEPS` pacotes à frente. Um passo sem pacote o sorteia na hora. A
planta não sorteia nenhum.

## 6. O que cada um aprende

| quem lê | estado | eventos | decisões | lógica |
|---|---|---|---|---|
| a rede | não | não (só que houve um passo) | não | não; com trabalho constante, o tempo não separa eventos |
| um nó supervisor, uma leitura | o dos seus controladores, se o histórico o determina | os do seu alfabeto, depois da leitura | não | as tabelas dos seus controladores |
| um nó, várias leituras | sem re-randomização: casam-se; com ela, não | idem | não | idem |
| um nó, leitura contínua | o dos seus controladores | os do seu alfabeto | não | idem |
| a planta | o que as decisões e os eventos revelam | todos | todas | o que as decisões revelam |
| a planta e o nó j | o dos controladores do nó j | todos | todas | as tabelas do nó j |

`scripts/exposure.py` mede, das tabelas, quanto da lógica e dos eventos um nó
tem (`docs/exposicao.md`); `scripts/linkability.py`, se duas leituras se
casam; `scripts/timing.py`, se o tempo das linhas separa eventos.

## 7. Auditoria

Igual à do protocolo 7, agora sobre o evento cifrado e as linhas: o
`des_audit` abre o compromisso com a semente do nó, confere a parcela e a chave
efêmera, **vira o nó** alimentando o mesmo motor com os quadros que a planta lhe
mandou e compara cada linha; recalcula a cadeia de cada passo e confere as
assinaturas. Um nó compilado para trapacear no passo 3 (`DES_CHEAT=3` no
`docker build`, grupo `cheat`) é apontado nesse passo e nessa linha.

## 8. Emulação do ESP32-S3

Durante um passo (só nele), cada multiplicação escalar leva pelo menos 113,6 ms
e o motor informa as outras operações: uma linha leva mais 15,9 ms + 0,38 ms por
ponto somado (as placas somam em coordenadas jacobianas), um teste de zero mais
10,7 ms, uma célula re-randomizada ou fundida 17,7 ms; quadros com pausa de 1 ms.
As constantes vêm das placas do PHE-SCT; `t_add` e o fixo da linha foram
ajustados às linhas de 133,5 ms (ct2) e 162,5 ms (ct3). Validação: com o
monolítico num nó (as duas placas), a emulação dá 1060,3 e 1920,8 ms por passo
contra 1119,3 e 2013,1 ms nas placas (−5,3 % e −4,6 %, da ordem dos ~60 ms de
Wi-Fi por passo que os containers não têm); a partida estimada, 56,3 e 207,7 s,
contra 55 e 206 s. O mesmo modelo de custo previu o ct4 (4184 estados) nas
placas em −1,1 % (artigo da T-ASE, Seção V-D).

## 9. Limitações que continuam

- **Ataques ativos**: um nó que manda linhas erradas não é barrado na hora; a
  auditoria o aponta depois. Uma planta que manda eventos falsos pode sondar a
  lógica dos controladores pelas decisões.
- **Planta + um nó**: juntos decifram as células daquele nó (no protocolo 7, com
  chave N-de-N, seriam precisos todos; aqui a escolha foi pelo custo: sem
  rodada de decifração, e cada nó só faz as suas linhas).
- **Leitura contínua** de um nó segue o estado dos seus controladores, sem
  decifrar nada, porque o nó conhece os seus eventos.
- A **planta é o gargalo**: testa todas as linhas em série (um teste por evento
  controlável por passo).
- Os tempos são de **containers com o custo do ESP32-S3 emulado**, não de placas.
