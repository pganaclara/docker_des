# Arquitetura: o PHE-SCT em N nós com os modulares locais localizados (protocolo 11)

Este documento explica `engine/des_split.h` e `tools/`: como o controle
supervisório parcialmente homomórfico das duas placas do
[PHE-SCT](https://github.com/lacsed/PHE-SCT) (até o commit `8214c5b`) foi
levado a **um nó planta e M nós supervisores**, um container cada, com os
**supervisores modulares locais localizados** gerados pelo UltraDES: um
controlador por supervisor modular local e por componente (agente) cujos
eventos ele controla, **filtrado para que todo evento seja injetivo** (o método
do PHE-SCT só move células), instalado no container desse
componente junto com o próprio componente da planta, cifrado.

O histórico (`git log`) tem a versão anterior: o motor `des_distributed` usado na
dissertação, até o commit `c35c80c`.

---

## 1. Visão geral

```
                 rede Docker "cell" (bridge) ─ UDP multicast 239.192.7.1:5079
   ┌──────────────┬────────────────┬────────────────┬─────┬────────────────┐
   │ node0        │ node1          │ node2          │ ... │ nodeM          │
   │ COORDENADOR  │ componente R1  │ componente C1  │     │ componente Cn  │
   │ dispara os   │ R1, cifrado    │ C1, cifrado    │     │                │
   │ controláveis;│ + INJ_{j,R1}   │ + INJ_{j,C1}   │     │                │
   │ temporizador │   cifrados     │   cifrados     │     │                │
   │ dos não ctrl;│                │                │     │                │
   │ 1 unidade/nó │                │                │     │                │
   │ parcela k_0  │ parcela k_1    │ parcela k_2    │     │ parcela k_M    │
   └──────────────┴────────────────┴────────────────┴─────┴────────────────┘
     as células do nó j cifradas sob (k_0 + k_j) G: só o coordenador e o nó j juntos
     estrela: todo quadro vai do coordenador a um nó ou volta (AES-256-GCM, 1400 bytes)
```

Com `DES_PLANTS_IN_NODES=1` (os cenários `*-loc-pl-*`), **um container por
componente da planta**: o nó do componente `G_i` guarda o próprio `G_i`, cifrado
como um controlador (uma linha por evento dele, que diz se o evento é possível),
e os controladores `INJ_{j,i}` do agente `G_i`. O node0 vira o **coordenador**:
guarda a parcela `k_0`, testa as linhas e, pelas decisões cifradas da planta e
dos controladores, sabe o que pode acontecer; os modelos da planta em claro
ficam nele só como oráculo (para conferir as decisões). Sem essa opção, o
node0 é a planta em claro e os nós guardam só controladores (o arranjo das
duas placas).

| PHE-SCT (duas placas) | aqui |
|---|---|
| uma placa supervisor com o monolítico | M nós, cada um com os controladores localizados de um ou mais componentes (ou, para comparar, o monolítico ou os modulares locais) |
| chave dividida entre as duas placas | a chave das células do nó j dividida entre a planta e o nó j |
| a placa supervisor recebe todo evento | o nó j recebe o evento só se está no alfabeto dos seus controladores; senão, "nenhum" (o mesmo quadro) |
| o evento move as células: uma permutação (todo evento do monolítico é injetivo) | o mesmo: os controladores localizados são filtrados até todo evento ser injetivo (seção 2), e o passo só move células (déficit 0) |
| a planta em claro, na placa da planta | cada componente da planta, cifrado, no container dos seus controladores; o coordenador dispara os controláveis e um temporizador faz acontecer os não controláveis |
| uma linha por evento controlável | uma linha por controlador e evento que ele decide |
| a placa supervisor faz D = -k_1 U a cada linha | o nó guarda W = -k_j U com cada célula: D é uma soma, sem multiplicação no passo |
| a placa da planta testa as linhas | uma unidade (thread) da planta por nó, em paralelo; opcionalmente duas (`DES_CORES=2`) |
| quadros autenticados com HMAC-SHA256; as linhas (cifras ElGamal) vão sem outra cifra | todo quadro cifrado e autenticado com AES-256-GCM: a rede não vê as linhas |
| um registro assinado por passo | um registro encadeado por passo, assinado a cada K passos (`DES_SIGN_EVERY`, padrão 10) |
| estoque de Enc(0) no boot, para o traço | estoque no boot para `DES_POOL_STEPS` passos, reposto entre eventos: execuções sem fim |
| células só se movem: duas leituras se casam | re-randomização opcional de toda célula a cada passo |
| — | trabalho constante opcional: as mesmas somas de pontos qualquer que seja o evento |

## 2. Os controladores localizados e filtrados (`tools/ultrades/`)

Os controladores localizados são **gerados pelo UltraDES** (UltraDES-Python
0.0.6, a versão do notebook do PHE-SCT), nada é localizado à mão:

```bash
tools/ultrades/run.sh                 # instala o .NET 8 e o UltraDES na primeira vez
tools/ultrades/run.sh fms --budget 100000
tools/ultrades/run.sh cluster_tool_4 --budget 10000 --local-only
```

`tools/ultrades/localize.py`:

1. monta as plantas e especificações de `tools/ultrades/models.py` (cópia literal
   da célula 4 do notebook `generator_ultrades.ipynb` do PHE-SCT, mais o ct5 e o ct6);
2. chama `LocalModularLocalizedSupervisor(plantas, especificações, orçamento)`
   do UltraDES, com `Multicore = False` (o resultado sai igual a cada execução)
   e orçamento de busca 100 000 (10 000 no ct4 e no ct5, onde 100 000 não
   terminou em 70 min): um `LOC(S_j; G_i)` por supervisor modular local `S_j` e
   por agente `G_i` cujos eventos controláveis ele desabilita em algum estado;
3. **filtra** cada controlador (`tools/ultrades/injective.py`): o método só move
   células, o que exige todo evento injetivo (dois estados nunca vão ao mesmo
   estado com o mesmo evento). Completar o evento revertendo as suas
   transições não basta para estes controladores: em 143 dos 997 pares
   controlador/evento ela não dá uma permutação, porque o evento sai de um estado
   em que ele mesmo entra. O motor liga, em ordem, cada estado em que o evento só
   entra a um de que ele só sai (comentário acima de `struct Moves`), o que dá uma
   permutação em todos.
   Os `S_j` satisfazem isso; a localização junta estados e quebra a
   injetividade em 12 dos 28 controladores de ct2, ct3 e FMS. O filtro não mexe
   no UltraDES nem no que ele calculou: lê, do produto de `S_j` com o
   controlador, quais estados de `S_j` cada estado do controlador agrupa, e
   **separa** esses grupos (nunca junta) até que, para todo evento, os estados
   de um grupo vão a um só grupo (determinismo) e venham de um só grupo
   (injetividade). No pior caso volta a `S_j`. Uma partição mais fina de uma
   cobertura de controle continua sendo uma, então o resultado ainda é um
   controlador localizado de `S_j`. A ordem das separações muda o resultado;
   fica o menor de 60 sorteios com semente (5 quando `S_j` passa de 5 000
   estados), reprodutível;
4. **verifica** os controladores filtrados: por módulo (sempre), a malha
   fechada das plantas do módulo com os seus controladores, explorada estado a
   estado (cada evento controlável permitido sse todo controlador que o decide o
   define), permite exatamente o que `S_j` permite; com os módulos não
   conflitantes (o UltraDES confere na localização), é a malha do monolítico.
   E, quando as composições cabem na memória (ct2, ct3, FMS), também **no
   próprio UltraDES**: `minimize(G || INJ_1 || ... || INJ_k)` isomorfo a
   `minimize(S)` (a) com cada controlador bloqueando o que não define e (b) com
   cada controlador completado por laços nos eventos que não decide;
5. escreve `engine/supervisor_loc_<problema>.h`: os controladores no formato
   `SupDesc`, os eventos que cada um decide (`LOC_DECIDES`), o agente de cada um
   e os componentes da planta.

`tools/ultrades/make_header.py` (`run.sh --header cluster_tool_5`) faz o
`supervisor_data_<problema>.h` rodando as células 5, 6, 6b e 7 do notebook
(para o ct5, que o PHE-SCT não tem).

| problema | monolítico | modulares locais | UltraDES (controladores, estados) | com convergência | filtrados (estados) | tempo (UltraDES + filtro) |
|---|---:|---:|---:|---:|---:|---:|
| ct2 | 45 | 10 + 18 | 5, 18 | 2 | 23 | 0,1 s |
| ct3 | 419 | 10 + 167 | 7, 158 | 5 | 607 | 45,6 s |
| ct4 | 4.184 | 10 + 1.661 | 9, 7.434 | 7 | 11.534 | 32,8 + 39,9 s |
| ct5 | 42.964 | 10 + 16.996 | 11, 137.717 | 9 | 152.961 | 254,6 + 1028 s |
| FMS | 45.504 | 7 supervisores, 327 | 16, 106 | 6 | 538 | 129,9 s |

Orçamento da redução do UltraDES: 10⁵ (ct2, ct3, FMS) e 10⁴ (ct4, ct5; com 10⁵ o ct4
não terminou em 70 min). O filtro desfaz boa parte da localização nos módulos grandes:
nos ct4 e ct5 os controladores do módulo grande ficam quase do tamanho de S_j (1594–1660
de 1661; 16992–16996 de 16996). O ct6 não foi feito: o maior S_j tem 176.648 estados,
acima dos índices de 16 bits do cabeçalho, e a localização levaria horas.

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
   passo 0; sorteia o estoque dos primeiros `DES_POOL_STEPS` passos e manda `READY(1)`.

## 4. Um passo

| mensagem | sentido | conteúdo |
|---|---|---|
| `STEP(k)` | planta → cada nó | o código do evento (ou "nenhum") XOR `HMAC(K_{j,k}, "event")`; depois os dois lados fazem `K_{j,k+1} = HMAC(K_{j,k}, "next")` |
| `DECS(k)` | nó → planta | uma linha por quadro: `(r, U, V, D_j)`, onde `(U, V)` = soma das células dos estados que permitem o evento da linha ⊞ Enc(0) e `D_j = -k_j U` = soma dos `W` dessas células e do Enc(0) |
| `SIGN(k)` | nó → planta | `h_k = SHA-256(h_{k-1} || k || evento cifrado || H(linhas) || T_k)` e `T_k` (seção 5); assinado no boot, a cada `DES_SIGN_EVERY` passos e no último |
| `READY(k+1)` | nó → planta | o estoque do passo seguinte está pronto |
| `NACK` | planta → nó | as linhas que faltam (depois de 2 × o intervalo entre linhas + 300 ms) |

O nó, ao receber `STEP(k)`: decifra o código; se for um evento do seu
alfabeto, move as células de cada controlador que o tem pela permutação do
evento (a mesma regra do `move_all` do PHE-SCT: cada estado que o evento deixa sem entrar
recebe a célula de um estado em que ele entra sem sair); com trabalho
constante, completa com somas fictícias até o máximo do nó; com
re-randomização, soma um Enc(0) a toda célula; manda as linhas, uma por
quadro, e o registro. A unidade do nó j na planta (uma thread com a sua cópia
da curva e do gerador) testa cada linha assim que chega, `V + D_j - k_0 U = O?`,
e confere as assinaturas; as unidades trabalham em paralelo. Com
`DES_CORES=2`, cada unidade tem duas threads.

**D pré-calculado**: cada célula e cada Enc(0) do estoque carregam
`W = -k_j U`, calculado quando são feitos; quando as células se movem ou são
re-randomizadas, os `W` acompanham. O `D_j` de uma linha é a soma dos `W`:
o nó não faz nenhuma multiplicação escalar no passo.

**Assinatura a cada K passos**: o registro é encadeado a cada passo; a
assinatura de Schnorr vem a cada `DES_SIGN_EVERY` passos (padrão 10). Uma
assinatura sobre `h_t` compromete o nó com todos os passos até t; um desvio fica
inegável na próxima assinatura, e a falta de uma assinatura devida é um desvio.

**Linhas alteradas** (`DES_CHANGED_ROWS=1`): o nó manda só as linhas dos
controladores que o evento moveu (as outras decisões não mudam). Menos linhas,
mas a contagem de quadros revela à rede quais nós o evento tocou.

**Eventos para todos** (`DES_LOCAL_EVENTS=0`): todo nó recebe todo evento, como
a placa supervisor do PHE-SCT. Serve para comparar.

**Planta nos nós e temporizadores** (`DES_PLANTS_IN_NODES=1`,
`DES_UNCTRL_MS`): cada componente da planta é um fator cifrado no nó do seu
agente, com uma linha por evento dele (controlável ou não) que diz se o evento
é possível no estado atual do componente. O coordenador fica sabendo, pelas
linhas da planta e dos controladores, o que pode acontecer, sem a planta em
claro. Ele dispara os eventos **controláveis** (permitidos pelos controladores
e possíveis na planta). Um evento **não controlável** que as linhas dizem
possível começa um **temporizador** no instante em que foi mandado o evento
que o tornou possível (o início da operação da máquina) e acontece
`DES_UNCTRL_MS` depois; um que deixa de ser possível tem o temporizador
cancelado. Para que o não controlável não espere, o coordenador segura um
controlável quando um temporizador venceria antes de o passo dele terminar
(pela média dos passos até ali). Um não controlável é **atrasado** quando, ao
vencer o temporizador, os supervisores ainda estavam no evento anterior; o
resumo conta quantos e o atraso máximo. Os cenários `*-loc-pl-*` usam 200 ms
(500 ms no ct4 e 5 s no ct5, onde um passo é mais longo), de 3 a 10 vezes o tempo
de um passo.

## 5. O estoque de Enc(0)

Por passo, o nó j precisa de um Enc(0) por linha e, com re-randomização, de um
por célula, cada um com o seu `W`; mover as células não gasta nenhum. No boot o nó
sorteia os pacotes dos primeiros `DES_POOL_STEPS` passos (0 = a execução toda; com
re-randomização, 1); entre eventos repõe o estoque até ter de novo tantos pacotes à
frente. Um passo sem pacote o sorteia na hora. A planta não sorteia nenhum.

**Aleatoriedade nova (protocolo 11).** Até o protocolo 10 os pacotes vinham só de
uma catraca, `z_{k+1} = HMAC(z_k, "next")`: quem lesse a memória inteira refazia
todos os Enc(0) seguintes e casava a leitura com as próximas, como se não houvesse
re-randomização. Agora, antes do pacote do passo k, o nó sorteia `u` do sistema
operacional e calcula `T_k = u·P` e

    z_k ← HMAC(z_k, "des_split fresh" ‖ k ‖ T_k ‖ x(u·A)),

em que `A = a·P` é a chave pública do auditor; apaga `u` e `u·A`, faz o pacote com
`z_k` e segue para `z_{k+1} = HMAC(z_k, "next")`. `T_k` vai no registro do passo e
na cadeia. A catraca protege os Enc(0) já usados, `u` os que ainda não foram
sorteados; uma leitura dá só os passos que já estão no estoque. O auditor refaz
`u·A = a·T_k`. `scripts/make_keys.py` cria a chave dele em `secrets/auditor` (só o
auditor a usa; nenhum container a recebe) e põe a pública na lista dos nós.

## 6. O que cada um aprende

| quem lê | estado | eventos | decisões | lógica |
|---|---|---|---|---|
| a rede | não | não (só que houve um passo; o tempo de resposta, medido em muitos passos, pode separar alguns) | não | não |
| um nó supervisor, uma leitura | o dos seus controladores, se o histórico o determina | os do seu alfabeto, depois da leitura | não | as tabelas dos seus controladores |
| um nó, várias leituras | sem re-randomização: casam-se; com ela, só o passo que já estava no estoque | idem | não | idem |
| um nó, leitura contínua | o dos seus controladores | os do seu alfabeto | não | idem |
| a planta | o que as decisões e os eventos revelam | todos | todas, de cada controlador | o que as decisões revelam |
| a planta e o nó j | o dos controladores do nó j | todos | todas | as tabelas do nó j |

`scripts/exposure.py` mede, das tabelas, quanto da lógica e dos eventos um nó
tem (`docs/exposicao.md`); `scripts/linkability.py`, se duas leituras se
casam; `scripts/timing.py`, se o tempo das linhas separa eventos.

## 7. Auditoria

O
`des_audit` abre o compromisso com a semente do nó, confere a parcela e a chave
efêmera, **vira o nó** alimentando o mesmo motor com os quadros que a planta lhe
mandou e compara cada linha; recupera a aleatoriedade nova de cada passo com a sua
chave privada (`DES_AUDITOR_KEY_FILE`; com outra chave nenhum passo
re-randomizado confere); recalcula a cadeia de cada passo e confere as
assinaturas (as devidas). Um nó compilado para trapacear no passo 3 (`DES_CHEAT=3` no
`docker build`, grupo `cheat`) é apontado nesse passo e nessa linha.

## 8. O custo de um passo

Não há emulação: os tempos são os dos containers. O que não depende da máquina é o
número de multiplicações escalares no caminho crítico. O nó não faz nenhuma durante
o passo, a unidade de cada nó testa as suas linhas em paralelo com as outras e a
assinatura vem a cada 10 passos: o caminho crítico é o número de linhas do nó mais
carregado, mais 0,3 por evento.

| problema | supervisores | nós | por passo | por evento |
|---|---|---|---|---|
| ct2 | monolítico | 1 | 7 | 7,3 |
| ct2 | localizados, por agente / um por nó | 2 / 5 | 6 / 3 | 6,3 / 3,3 |
| ct3 | monolítico | 1 | 11 | 11,3 |
| ct3 | localizados, por agente / um por nó | 3 / 7 | 6 / 3 | 6,3 / 3,3 |
| FMS | localizados, por agente / um por nó | 8 / 16 | 22 / 5 | 22,3 / 5,3 |

## 9. Limitações que continuam

- **Ataques ativos**: um nó que manda linhas erradas não é barrado na hora; a
  auditoria o aponta depois. Uma planta que manda eventos falsos pode sondar a
  lógica dos controladores pelas decisões.
- **Planta + um nó**: juntos decifram as células daquele nó (no protocolo 7, com
  chave N-de-N, seriam precisos todos; aqui a escolha foi pelo custo: sem
  rodada de decifração, e cada nó só faz as suas linhas).
- **Leitura contínua** de um nó segue o estado dos seus controladores, sem
  decifrar nada, porque o nó conhece os seus eventos.
- A **planta precisa de uma unidade por nó** para as unidades trabalharem em
  paralelo: cada teste de zero é uma multiplicação por `k_0`, que ninguém mais
  pode fazer; as linhas do nó mais carregado limitam o passo.
- Como o UltraDES localiza por supervisor e agente, um evento decidido por dois
  controladores tem duas linhas: a planta fica sabendo a decisão de cada
  supervisor modular local, não só a conjunção.
- **Re-randomizar custa tempo entre eventos**: (linhas + células do maior nó) × ~1 ms
  aqui; o passo do estoque ainda é legível, a auditoria não sabe se `u` foi mesmo
  sorteado, e quem tiver a chave do auditor e os registros refaz os Enc(0).
- Um desvio só é atribuído na próxima assinatura (até K passos depois).
- Os tempos são de **containers num mesmo hospedeiro** (4 processadores
  compartilhados), não de placas; o protocolo distribuído não rodou em placas.
- O **tempo de resposta** ainda pode separar alguns eventos para quem mede muitos
  passos (o espalhamento entre eventos é 1,0 a 3,5 vezes o desvio-padrão dentro
  de um evento).
