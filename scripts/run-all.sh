#!/usr/bin/env bash
# =============================================================================
# run-all.sh — run groups of scenarios and tabulate them
# =============================================================================
#   scripts/run-all.sh                 the main suite: every problem and family, this machine's speed
#   scripts/run-all.sh fms             FMS on 1..7 supervisor nodes, this machine's speed
#   scripts/run-all.sh emu             the ESP32-S3's costs in the steps (ct2, ct3, ct4, FMS on 1..7)
#   scripts/run-all.sh loss            frame loss (5 and 10 %)
#   scripts/run-all.sh plan            long runs of the planner (coverage of the decisions)
#   scripts/run-all.sh audit           runs whose every supervisor node is then audited (DES_AUDIT=1)
#   scripts/run-all.sh ct2-mono-1 ...  these scenarios
#   REPEAT=3 scripts/run-all.sh fms    every scenario 3 times
#
# Writes results/<timestamp>-<group>/: one folder per run (scripts/run.sh), and
# tabela.md / tabela.json over all of them (scripts/table.py).
# =============================================================================
set -euo pipefail
cd "$(dirname "$0")/.."

group=${1:-base}
case $group in
  base) list=(sf-mono-1 esf-lmod-2 ct2-mono-1 ct2-lmod-1 ct2-lmod-2 ct2-red-2
              ct3-mono-1 ct3-lmod-1 ct3-lmod-2 ct3-red-2 fms-lmod-1 fms-lmod-7 fms-red-1 fms-red-7
              ct4-red-2 ct4-lmod-2 ct4-lmod-1 ct4-mono-1) ;;
  fms)  list=(fms-lmod-1 fms-lmod-2 fms-lmod-3 fms-lmod-4 fms-lmod-5 fms-lmod-6 fms-lmod-7) ;;
  emu)  list=(emu-ct2-mono-1 emu-ct2-lmod-2 emu-ct3-mono-1 emu-ct3-lmod-2
              emu-fms-lmod-1 emu-fms-lmod-2 emu-fms-lmod-3 emu-fms-lmod-4 emu-fms-lmod-5
              emu-fms-lmod-6 emu-fms-lmod-7 emu-fms-red-7 emu-ct4-lmod-2) ;;
  loss) list=(loss5-ct2-lmod-2 loss10-ct2-lmod-2 loss5-fms-lmod-7) ;;
  plan) list=(plan-ct2-lmod-2 plan-ct3-lmod-2 plan-fms-lmod-7 plan-fms-red-7) ;;
  audit) export DES_AUDIT=1
        list=(ct2-mono-1 ct2-lmod-2 ct3-lmod-2 fms-lmod-7 fms-red-7 loss5-ct2-lmod-2) ;;
  *)    list=("$@"); group=custom ;;
esac

[[ -s secrets/pubs ]] || python3 scripts/make_keys.py secrets
docker image inspect docker-des:phe >/dev/null 2>&1 || docker compose build node0

dir="results/$(date +%Y%m%d-%H%M%S)-$group"
mkdir -p "$dir"
fails=0
for ((r = 1; r <= ${REPEAT:-1}; ++r)); do
    for s in "${list[@]}"; do
        echo "== [$r/${REPEAT:-1}] $s"
        QUIET=1 DES_RESULTS_DIR="$dir" scripts/run.sh "scenarios/$s.env" > "$dir/.last.out" 2>&1 \
            || { fails=$((fails + 1)); tail -3 "$dir/.last.out"; }
        grep -E "^- step|^\*\*" "$dir/.last.out" || true
    done
done
rm -f "$dir/.last.out"
python3 scripts/table.py "$dir"
echo "== $fails run(s) with problems; everything in $dir"
