# Arquitetura: o PHE-SCT em N nós com os modulares locais localizados (protocolo 10)

Este documento explica `engine/des_split.h` e `tools/`: como o controle
supervisório parcialmente homomórfico das duas placas do
[PHE-SCT](https://github.com/lacsed/PHE-SCT) (até o commit `8214c5b`) foi
levado a **um nó planta e M nós supervisores**, um container cada, com os
**supervisores modulares locais localizados** gerados pelo UltraDES: um
controlador pequeno por supervisor modular local e por componente (agente) cujos
eventos ele controla, instalado no nó desse componente.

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
   │ eventos,     │ LOC_{j,i} do   │ LOC_{j,i} do   │     │                │
   │ decisões;    │ seu componente │ seu componente │     │                │
   │ 1 unidade/nó │                │                │     │                │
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
| o evento move as células: permutação quando injetivo; quando converge, o `move_all` já soma as células e sorteia Enc(0) no passo (nunca exercitado com o monolítico) | a mesma regra, exercitada pelos localizados; os Enc(0) do déficit vêm do estoque |
| uma linha por evento controlável | uma linha por controlador e evento que ele decide |
| a placa supervisor faz D = -k_1 U a cada linha | o nó guarda W = -k_j U com cada célula: D é uma soma, sem multiplicação no passo |
| a placa da planta testa as linhas | uma unidade (thread) da planta por nó, em paralelo; opcionalmente duas (`DES_CORES=2`) |
| um registro assinado por passo | um registro encadeado por passo, assinado a cada K passos (`DES_SIGN_EVERY`, padrão 10) |
| estoque de Enc(0) no boot, para o traço | estoque no boot para K passos, reposto entre eventos: execuções sem fim |
| células só se movem: duas leituras se casam | re-randomização opcional de toda célula a cada passo |
| — | trabalho constante opcional: as mesmas somas de pontos qualquer que seja o evento |

## 2. Os controladores localizados (`tools/ultrades/`)

Os controladores localizados são **gerados pelo UltraDES** (UltraDES-Python
0.0.6, a versão do notebook do PHE-SCT), nada é localizado à mão:

```bash
tools/ultrades/run.sh                 # instala o .NET 8 e o UltraDES na primeira vez
tools/ultrades/run.sh fms --budget 100000
```

`tools/ultrades/localize.py`:

1. monta as plantas e especificações de `tools/ultrades/models.py` (cópia literal
   da célula 4 do notebook `generator_ultrades.ipynb` do PHE-SCT);
2. chama `LocalModularLocalizedSupervisor(plantas, especificações, orçamento)`
   do UltraDES, com `Multicore = False` (o resultado sai igual a cada execução)
   e orçamento de busca 100 000 (sem limite, nada é reduzido): um `LOC(S_j; G_i)`
   por supervisor modular local `S_j` e por agente `G_i` cujos eventos
   controláveis ele desabilita em algum estado;
3. **verifica no próprio UltraDES** que `minimize(G || LOC_1 || ... || LOC_k)` é
   isomorfo a `minimize(S)` (o monolítico): (a) com cada controlador bloqueando o
   que não define e (b) com cada controlador completado por laços nos eventos do
   seu alfabeto que ele não decide — ou seja, a malha fechada é a do monolítico
   e nenhum controlador precisa seguir um evento que não define;
4. escreve `engine/supervisor_loc_<problema>.h`: os controladores no formato
   `SupDesc`, os eventos que cada um decide (`LOC_DECIDES`), o agente de cada um
   e os componentes da planta.

`tools/check/` (Python puro) só confere os cabeçalhos de novo, independentemente.

| problema | monolítico | modular local | localizado (UltraDES) | nós por agente | tempo do UltraDES |
|---|---|---|---|---|---|
| ct2 | 45 | 10 + 18 | 5 controladores, 18 estados | 2 (clusters) | 0,1 s |
| ct3 | 419 | 10 + 167 | 7 controladores, 158 estados | 3 (clusters) | 45,6 s |
| FMS | 45 504 | 327 (7 supervisores) | 16 controladores, 106 estados | 8 (máquinas) | 129,9 s |

Dos 28 controladores, 12 têm eventos que convergem, com déficits de até 19.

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
| `DECS(k)` | nó → planta | uma linha por quadro: `(r, U, V, D_j)`, onde `(U, V)` = soma das células dos estados que permitem o evento da linha ⊞ Enc(0) e `D_j = -k_j U` = soma dos `W` dessas células e do Enc(0) |
| `SIGN(k)` | nó → planta | `h_k = SHA-256(h_{k-1} || k || evento cifrado || H(linhas))`; assinado no boot, a cada `DES_SIGN_EVERY` passos e no último |
| `READY(k+1)` | nó → planta | o estoque do passo seguinte está pronto |
| `NACK` | planta → nó | as linhas que faltam (depois de 2 × o intervalo entre linhas + 300 ms) |

O nó, ao receber `STEP(k)`: decifra o código; se for um evento do seu
alfabeto, atualiza o vetor de cada controlador que o tem (soma das células que
convergem, células "de volta", Enc(0) do estoque para o déficit); com trabalho
constante, completa com somas fictícias até o máximo do nó; com
re-randomização, soma um Enc(0) a toda célula; manda as linhas, uma por
quadro, e o registro. A unidade do nó j na planta (uma thread com a sua cópia
da curva e do gerador) testa cada linha assim que chega, `V + D_j - k_0 U = O?`,
e confere as assinaturas; as unidades trabalham em paralelo. Com
`DES_CORES=2`, cada unidade tem duas threads.

**D pré-calculado**: cada célula e cada Enc(0) do estoque carregam
`W = -k_j U`, calculado quando são feitos; quando as células se movem, se somam
ou são re-randomizadas, os `W` acompanham. O `D_j` de uma linha é a soma dos `W`:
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

## 5. O estoque de Enc(0)

Por passo, o nó j precisa de um Enc(0) por linha, do maior déficit de um evento
nos seus controladores e, com re-randomização, de um por célula, cada um com o
seu `W`. Os do passo k
vêm de `z_k`, com `z_{k+1} = HMAC(z_k, "next")` assim que o pacote do passo k
fica pronto. No boot o nó sorteia os pacotes dos primeiros `DES_POOL_STEPS`
passos (0 = a execução toda); entre eventos repõe o estoque até ter de novo
`DES_POOL_STEPS` pacotes à frente. Um passo sem pacote o sorteia na hora. A
planta não sorteia nenhum.

## 6. O que cada um aprende

| quem lê | estado | eventos | decisões | lógica |
|---|---|---|---|---|
| a rede | não | não (só que houve um passo; o tempo de resposta, medido em muitos passos, pode separar alguns) | não | não |
| um nó supervisor, uma leitura | o dos seus controladores, se o histórico o determina | os do seu alfabeto, depois da leitura | não | as tabelas dos seus controladores |
| um nó, várias leituras | sem re-randomização: casam-se; com ela, não | idem | não | idem |
| um nó, leitura contínua | o dos seus controladores | os do seu alfabeto | não | idem |
| a planta | o que as decisões e os eventos revelam | todos | todas, de cada controlador | o que as decisões revelam |
| a planta e o nó j | o dos controladores do nó j | todos | todas | as tabelas do nó j |

`scripts/exposure.py` mede, das tabelas, quanto da lógica e dos eventos um nó
tem (`docs/exposicao.md`); `scripts/linkability.py`, se duas leituras se
casam; `scripts/timing.py`, se o tempo das linhas separa eventos.

## 7. Auditoria

Igual à do protocolo 7, agora sobre o evento cifrado e as linhas: o
`des_audit` abre o compromisso com a semente do nó, confere a parcela e a chave
efêmera, **vira o nó** alimentando o mesmo motor com os quadros que a planta lhe
mandou e compara cada linha; recalcula a cadeia de cada passo e confere as
assinaturas (as devidas). Um nó compilado para trapacear no passo 3 (`DES_CHEAT=3` no
`docker build`, grupo `cheat`) é apontado nesse passo e nessa linha.

## 8. Comparação com as duas placas

Não há emulação: os tempos são os dos containers. A comparação com as placas
é pelo número de multiplicações escalares no caminho crítico de um passo, a
operação que domina nas placas (113,6 ms cada, medidos no artigo da T-ASE).
Nas placas, uma por linha mais o último teste de zero, e mais três por evento
(assinar e conferir o registro); aqui o nó não faz nenhuma, a unidade de cada
nó testa as suas linhas em paralelo com as outras e a assinatura vem a cada 10
passos: o caminho crítico é o número de linhas do nó mais carregado, mais 0,3
por evento.

| problema | implementação | nós | por passo | por evento |
|---|---|---|---|---|
| ct2 | duas placas, monolítico (1,36 s por evento, medido) | 1 | 8 | 11 |
| ct2 | localizado, por agente / um por nó | 2 / 5 | 5 / 2 | 5,3 / 2,3 |
| ct3 | duas placas, monolítico (2,25 s por evento, medido) | 1 | 12 | 15 |
| ct3 | localizado, por agente / um por nó | 3 / 7 | 6 / 3 | 6,3 / 3,3 |
| FMS | localizado, por agente / um por nó | 8 / 16 | 22 / 5 | 22,3 / 5,3 |

O FMS nunca rodou nas placas: o monolítico (45 504 estados) não cabe nelas.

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
- Um desvio só é atribuído na próxima assinatura (até K passos depois).
- Os tempos são de **containers num mesmo hospedeiro** (4 processadores
  compartilhados), não de placas; o protocolo distribuído não rodou em placas.
- O **tempo de resposta** ainda pode separar alguns eventos para quem mede muitos
  passos (o espalhamento entre eventos é 1,1 a 4,6 vezes o desvio-padrão dentro
  de um evento).
