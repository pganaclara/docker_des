# Artigo 1 — da TAC para a T-ASE: o que mudou e por quê

Arquivos desta pasta:

| arquivo | o que é |
|---|---|
| `TASE-main.tex` | o artigo revisado; **toda mudança em vermelho com `\AG{...}`**, remoções em vermelho riscado (`\AG{\sout{...}}`) e blocos com matemática removidos como linhas comentadas, com uma nota vermelha `\AGcut{...}` no lugar |
| `ntp.tex` | a *Note to Practitioners*, agora num arquivo à parte (`\input{ntp}` no principal), também marcada com `\AG` |
| `TASE-main-original-TAC.tex` | o `.tex` enviado, sem mudanças (para comparar: `diff` ou `latexdiff`) |
| `TASE-main-marcado.pdf` | o revisado compilado, com as marcas |
| `TASE-main-limpo.pdf` | o revisado como ficaria sem as marcas (`\AG{x}` → `x`, riscados somem) |
| `../references.bib` | a bibliografia, reconstruída a partir da lista de referências do PDF da TAC (o `.bib` não veio anexado); com ela o original compila com as mesmas 12 páginas e a mesma numeração [1]–[46] |

Para compilar é preciso também o `attacker.pdf` de vocês (o da figura 1).

## 1. O que a T-ASE exige e o artigo não cumpria

Conferido nas páginas da IEEE-RAS para autores da T-ASE (ver fontes no fim):

| exigência | antes | agora |
|---|---|---|
| resumo ≤ 200 palavras | 199 | 194 (com a nova frase do modelo de custo) |
| *Note to Practitioners* de 100 a 300 palavras, sem jargão, potencial **e limitações** "para um colega da indústria" | 284, dentro do texto principal | 296, em `ntp.tex`; ganhou o que um engenheiro precisa para decidir (tempo de partida, como prever os tempos antes de montar); tirei a frase de trabalhos futuros, que não é para o praticante |
| revisão **duplo-anônima** | autores e biografias comentados (ok), mas o fonte ainda tinha o link `github.com/lacsed/PHE-SCT` num comentário | link removido do fonte; a nota de rodapé continua "code will be made available upon acceptance"; [33] já é citado em terceira pessoa |
| foco em automação (aplicação, implementação, engenharia) | contribuição essencialmente teórica + experimento | nova contribuição 4 e nova Seção V-D (abaixo) |
| limite de páginas (12 páginas sem cobrança extra, segundo a página principal; outra página da RAS fala em 10 — **confiram no portal**) | 12 | 12 páginas + ~8 linhas de referências na versão limpa (ver item 4) |

## 2. Mudanças de conteúdo (todas com `\AG`)

1. **Título**: "... Partially Homomorphic Encryption **on Microcontrollers**" — a T-ASE valoriza implementação; se preferirem o título antigo, é só tirar o `\AG{}`.
2. **Resumo**: saiu a frase "We discuss informally what ... can learn" (está no corpo) e entrou o modelo de custo validado.
3. **Index Terms**: + *embedded systems, industrial automation*.
4. **Introdução**: uma frase sobre por que a leitura de memória é realista numa célula (dispositivo ao alcance de técnicos e da rede da planta; um *dump* não quebra cifra nenhuma); nova contribuição 4; roteiro das seções atualizado.
5. **Nova Seção V-D, "Sizing a deployment"**: um modelo de custo com cinco constantes medidas nas placas,
   - passo: `T_step ≈ n_c·t_r + t_z + t_n`, com `t_r = t_m + t_0 + 2·n̄·t_a`;
   - partida: `T_boot ≈ 2·t_m·(|Q_S| + n_c·K)`;
   - `t_m = 113,6 ms`, `t_z = 124,3 ms`, `t_n ≈ 60 ms` (do artigo), `t_a = 0,38 ms` e `t_0 = 15,9 ms` (ajustados às linhas de 133,5 ms e 162,5 ms da Tabela I, com n̄ = 5,3 e 43,5 células por linha, contadas nos cabeçalhos).
6. **Seção VI**: validação do modelo. Nos dois supervisores da Tabela I dá 1 118,9 e 1 972,8 ms (medidos 1 119,3 e 2 013,1) e 54,8 e 205,2 s de partida (medidos 55,0 e 205,8). **Teste fora da amostra**: o cluster tool de 4 clusters (4184 estados, 15 linhas, n̄ = 410,3), que não entrou no ajuste: previsto 441,3 ms por linha e 6 803,8 ms por passo, medido 441,8 e 6 876,1 ms (−1,1 %); partida prevista 950,6 s, medida 952,8 s.
   > **Confiram antes de submeter:** a corrida do ct4 está no histórico do PHE-SCT (commit `d2a5e2f`, README, e `56356f0` para os 441,8 ms por linha), feita com o firmware anterior ao *stock* de Enc(0) — o que não muda o passo, mas é um dado que não estava no artigo da TAC.
7. **Seção VII-B**: a escala como limitação explícita (16 min para encriptar o estado do ct4; o método serve até alguns milhares de estados; plantas maiores pedem supervisores modulares, que a Seção IV não cobre). A parte que estava no parágrafo "Each operation has a fixed cost ..." foi riscada porque o modelo de custo a substitui.
8. **Conclusões**: o modelo de custo e, nos trabalhos futuros, "modular supervisors distributed over several devices" (sem citar o segundo artigo, por causa do anonimato).

## 3. Correções de texto (também com `\AG`)

- "presents the method illustrating in a running example" → "presents the method with a running example";
- *Accountability*: "A trusted" → "a trusted" (os outros itens começam em minúscula);
- Definição 3: "a 1-hot current state matrix |Q_S|×1" → "the one-hot current state vector x ∈ {0,1}^{|Q_S|}";
- "Fig~\ref" → "Fig.~\ref";
- **inconsistência**: o item *Avoid multiplications* citava `c''` (de β₁ depois de α₁), mas esse trecho do Exemplo 6 está comentado no fonte — `c''` aparecia no PDF sem ter sido definido. Removido;
- espaços espúrios antes de unidades ("1.12 \,s", "133.5 \,ms", "0.25 \,s", "5.2 \,ms").

## 4. Cortes para caber (riscados ou comentados com nota)

Para compensar o que entrou: Remark 1 (artefato da curva de 9 pontos, cujo ponto — as máscaras novas — já está na Seção IV-E), a parte do Apêndice que repetia a Seção II-B e o Exemplo 4 (ficou a Tabela III e uma frase), uma frase de abertura da Seção IV e da Seção V, a frase "Encryption is complementary to obfuscation" e a legenda das Figuras 1 e da Tabela II encurtadas. Mesmo assim a versão limpa tem 12 páginas e ~8 linhas (as referências [42]–[46] caem na 13ª). Se o limite for 12, sugestões para cortar mais: o parágrafo da alternativa por *secret sharing* na introdução, ou a Fig. 5 (largura dupla).

## 5. O que mais precisa ser feito (fora do `.tex`)

1. **Carta de submissão**: a T-ASE pergunta se o artigo já foi submetido a outro lugar. Digam que é uma versão revisada de um artigo rejeitado na TAC e, se tiverem os pareceres, respondam a cada ponto numa carta — revisores repetidos são comuns entre TAC e T-ASE em SED.
2. **Os pareceres da TAC não vieram anexados.** As mudanças acima são as que a T-ASE pede e as que encontrei lendo o texto; se mandarem os pareceres eu cruzo ponto a ponto.
3. **Experimentos com repetição**: a Tabela I é de uma corrida por tamanho. Com placas à mão, 5 corridas por supervisor com média ± IC 95 % (como o docker_des faz) responderiam a uma pergunta previsível de revisor.
4. **Código**: no anonimato, "available upon acceptance" está certo; uma alternativa é um repositório anônimo (ex.: anonymous.4open.science) com o `des_split`.
5. **Versão final**: descomentar autores e biografias (as fotos `foto_ana.png` etc.), voltar o link do PHE-SCT na nota de rodapé.

## Fontes

- [T-ASE — Information for Authors (IEEE RAS)](https://www.ieee-ras.org/publications/t-ase/information-for-authors-t-ase)
- [T-ASE — Note to Practitioners (IEEE RAS)](https://www.ieee-ras.org/publications/t-ase/information-for-authors/t-ase-note-to-practitioners/)
- [T-ASE — FAQ (IEEE RAS)](https://www.ieee-ras.org/publications/t-ase/frequently-asked-questions/)
