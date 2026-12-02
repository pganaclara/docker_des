# Resultados de referência (protocolo 10)

Gerados por `scripts/run-all.sh <grupo>` (ver o README principal). Cada pasta de grupo tem uma pasta por execução (logs de cada nó, `summary.md`, `summary.json`, as auditorias) e `tabela.md`; as transcrições binárias (`run.bin`) não foram guardadas.

- [`20261202-103148-base`](20261202-103148-base/tabela.md): 33 execuções
- [`20261202-103550-audit`](20261202-103550-audit/tabela.md): 6 execuções
- [`20261202-103800-cheat`](20261202-103800-cheat/tabela.md): 2 execuções
- [`20261202-103820-loss`](20261202-103820-loss/tabela.md): 12 execuções
- [`20261202-104727-plan`](20261202-104727-plan/tabela.md): 12 execuções
- [`20261202-105542-reads`](20261202-105542-reads/tabela.md): 5 execuções
- [`20261202-105622-emu`](20261202-105622-emu/tabela.md): 55 execuções
- [`20261202-121251-options`](20261202-121251-options/tabela.md): 18 execuções
- [`20261202-122533-scale`](20261202-122533-scale/tabela.md): 24 execuções

Análises: [`linkability.md`](20261202-105542-reads/linkability.md) (duas leituras), [`timing.md`](20261202-105622-emu/timing.md) (tempo por evento), [`../exposicao.md`](../exposicao.md) (o que um nó expõe). O grupo `cheat` falha de propósito: os nós trapaceiam no passo 3 e a auditoria os aponta.
