# docs/resultados — as execuções de referência

Cada pasta é uma chamada de `scripts/run-all.sh` (o grupo está no nome); cada
subpasta, uma execução de `scripts/run.sh`: os logs dos nós, `summary.md`/`summary.json`
e, nas execuções auditadas, `audit_nodeK.txt` (as transcrições `run.bin` ficaram de
fora: até 23 MB cada). `tabela.md` resume o grupo.

| pasta | o quê |
|---|---|
| `20261104-125801-base` | a suíte principal: todos os problemas e famílias, neste computador |
| `20261104-163649-custom` | mais duas execuções de cada cenário pequeno da suíte (tempos nativos variam) |
| `20261104-133919-emu` | com o custo do ESP32-S3 emulado nos passos |
| `20261104-154635-fms` | FMS em 1 a 7 nós supervisores, três vezes |
| `20261104-161017-loss` | perda de 5 e 10 % dos quadros |
| `20261104-161444-plan` | o planejador: 500–1000 passos |
| `20261104-190853-audit` | execuções auditadas: cada nó refeito da sua semente pelo `des_audit` |

Os grupos até `plan` rodaram com o motor de hash `c003b7cf` (commit `e5768e8`); o
grupo `audit`, com `1fdd0e81`, que só acrescenta o gancho de teste `DES_TEST_CHEAT_STEP`
(desligado por padrão) e o auditor.
