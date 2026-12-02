# engine/ — o motor e de onde vem cada arquivo

| arquivo | origem | papel |
|---|---|---|
| `des_split.h` | **este repositório**: o `des_split.h` do [`lacsed/PHE-SCT`](https://github.com/lacsed/PHE-SCT) até o commit `8214c5b` (2026-11-20), generalizado de duas placas para N nós (protocolo 10) | o protocolo: a chave das células de cada nó dividida com a planta, o evento cifrado por catraca, as células que se movem (e se somam quando o evento converge), uma linha por controlador, o estoque de Enc(0), o registro auditável |
| `des_transport.h` | cópia byte a byte do `des_split/des_transport.h` do PHE-SCT | transporte UDP/IP multicast (RFC 1112) |
| `supervisor_data_*.h` | cópias byte a byte dos cabeçalhos do [`esp32_crypto`](https://github.com/pganaclara/esp32_crypto) (commit `d281ad1`), gerados pelo notebook UltraDES | os supervisores: monolítico (`MONO`), modulares locais (`LMOD`) e modulares locais reduzidos (`LMOD_RED`) |
| `supervisor_loc_*.h` | **gerados aqui** por `tools/localize.py` | os controladores localizados (`LOC`), um por evento controlável, e os componentes da planta |

O que vem de cada commit do PHE-SCT depois de `760003a`:

| commit | o que é | aqui |
|---|---|---|
| `596aff5` | a planta manda o evento ao supervisor, cifrado; as células se movem | sim, a cada nó, com "nenhum" para os eventos fora do alfabeto do nó |
| `56356f0` | NACK depois de duas vezes o intervalo entre linhas | sim, por nó |
| `f703c2c` | a chave dos eventos de uma chave efêmera (protocolo 8) | sim, uma por nó |
| `72ea92e` | cada evento uma permutação das células (protocolo 9) | sim, e generalizado: soma + Enc(0) quando o evento converge |
| `f0ee368` | uma linha por evento controlável | sim: uma por controlador (com os localizados, uma por evento) |
| `8214c5b` | os Enc(0) no boot (estoque) | sim, e reposto entre eventos |
| `d2a5e2f`, `bc1fbc3`, `65e776c` | resultados nas placas | usados para calibrar e validar a emulação |

`SHA256SUMS` guarda os hashes dos arquivos copiados (não do `des_split.h` nem
dos `supervisor_loc_*.h`, que nascem aqui); o `Dockerfile` os confere antes de compilar:

```bash
cd engine && sha256sum -c SHA256SUMS
```
