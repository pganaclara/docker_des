# engine/ — o motor e de onde vem cada arquivo

| arquivo | origem | papel |
|---|---|---|
| `des_split.h` | **este repositório**: o `des_split.h` do [`lacsed/PHE-SCT`](https://github.com/lacsed/PHE-SCT) (commit `760003a`, 2026-11-04), generalizado de duas placas para N nós | o protocolo: chave dividida em N partes, candidatos com rótulos permutados, vetores cifrados por fator, somas cegadas, partes da decifração, registro auditável |
| `des_transport.h` | cópia byte a byte do `des_split/des_transport.h` do PHE-SCT | transporte UDP/IP multicast (RFC 1112) |
| `supervisor_data_*.h` | cópias byte a byte dos cabeçalhos do [`esp32_crypto`](https://github.com/pganaclara/esp32_crypto) (commit `d281ad1`), gerados pelo notebook UltraDES | os supervisores: monolítico (`MONO`), modulares locais (`LMOD`) e modulares locais reduzidos (`LMOD_RED`) |

O que muda do `des_split.h` do PHE-SCT para este:

- **N nós em vez de duas placas.** Um nó é a planta (`DES_NODE=0`); os outros
  são nós supervisores, cada um com um ou mais **fatores**: o supervisor
  monolítico sozinho, ou os supervisores modulares locais do cabeçalho, cada
  um com o seu vetor cifrado.
- **Chave N-de-N.** Cada nó sorteia a sua parcela e prova que a conhece
  (Schnorr); a chave pública conjunta é a soma das parcelas. As chaves de
  sessão (planta ↔ cada nó) dependem do resumo de todas as parcelas, então
  dois nós que viram chaves diferentes não conversam.
- **Decisões por vetos cegados.** Uma linha com um só fator é somada como no
  PHE-SCT (estados que permitem o evento, mais `Enc(0)`). Uma linha com vários
  fatores soma os **vetos** (estados que não permitem), e cada nó multiplica a
  sua parte por um escalar aleatório: a planta só descobre se o evento é
  permitido, não quantos fatores o proíbem. Cada nó manda a sua parte da
  decifração (`PART`) do `U` que a planta lhe envia (`DEC`).
- **Tabela fixa para Y.** As multiplicações por `Y` usam uma tabela
  pré-calculada, como as por `G`: uma cifra de zero custa ~35 % menos.
- O resto — candidatos com `Enc(0)` próprio e rótulos permutados a cada passo,
  reservatório de `Enc(0)` da planta, preparação entre eventos, reenvio por
  `NACK`, quadros de 1400 bytes, registro assinado a cada passo — é o do
  PHE-SCT.

`SHA256SUMS` guarda os hashes dos arquivos copiados (não do `des_split.h`, que
nasce aqui); o `Dockerfile` os confere antes de compilar:

```bash
cd engine && sha256sum -c SHA256SUMS
```
