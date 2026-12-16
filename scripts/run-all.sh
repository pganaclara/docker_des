#!/usr/bin/env bash
# =============================================================================
# run-all.sh — run groups of scenarios and tabulate them
# =============================================================================
#   scripts/run-all.sh                 base: ct2, ct3, FMS; monolithic, local modular, localized; this machine
#   scripts/run-all.sh emu             the same with the ESP32-S3's costs in the steps (the monolithic
#                                      supervisor on the two boards is the paper's measurement)
#   scripts/run-all.sh options         changed rows only; every node told every event (ESP32-S3 costs)
#   scripts/run-all.sh scale           the localized controllers on 1 node .. one node per controller (ESP32-S3 costs)
#   scripts/run-all.sh dualcore        the same with two cores per plant unit (DES_CORES=2, an upper bound)
#   scripts/run-all.sh loss            frame loss (5 and 10 %)
#   scripts/run-all.sh plan            1000 steps of the planner, the stock topped up between events
#   scripts/run-all.sh reads           fingerprints of the cells after every step (scripts/linkability.py)
#   scripts/run-all.sh audit           runs whose every supervisor node is then audited (DES_AUDIT=1)
#   scripts/run-all.sh cheat           nodes built to deviate at step 3: the audit must find it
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
  base) list=(ct2-mono-1 ct2-lmod-2 ct2-loc-2 ct3-mono-1 ct3-lmod-2 ct3-loc-3 fms-lmod-7 fms-loc-8
              ct2-loc-2-priv ct3-loc-3-priv fms-loc-8-priv) ;;
  emu)  list=(emu-ct2-lmod-2 emu-ct2-loc-2 emu-ct2-loc-2-priv emu-ct2-loc-5
              emu-ct3-lmod-2 emu-ct3-loc-3 emu-ct3-loc-3-priv emu-ct3-loc-7
              emu-fms-lmod-7 emu-fms-loc-8 emu-fms-loc-8-priv emu-fms-loc-16) ;;
  options) list=(emu-ct2-loc-2-chg emu-ct2-loc-2-all emu-ct3-loc-3-chg emu-ct3-loc-3-all
              emu-fms-loc-8-chg emu-fms-loc-8-all) ;;
  scale) list=(emu-ct2-loc-1 emu-ct2-loc-2 emu-ct2-loc-5 emu-ct3-loc-1 emu-ct3-loc-3 emu-ct3-loc-7
              emu-fms-loc-1 emu-fms-loc-2 emu-fms-loc-4 emu-fms-loc-8 emu-fms-loc-16) ;;
  dualcore) list=(emu-ct2-loc-2-dc emu-ct2-loc-5-dc emu-ct3-loc-3-dc
              emu-ct3-loc-7-dc emu-fms-loc-8-dc emu-fms-loc-16-dc) ;;
  loss) list=(loss5-ct2-loc-2 loss10-ct2-loc-2 loss10-ct3-loc-3 loss10-fms-loc-8) ;;
  plan) list=(plan-ct2-loc-2 plan-ct3-loc-3 plan-fms-loc-8 plan-ct3-mono-1) ;;
  reads) list=(reads-ct3-mono-1 reads-ct3-loc-3 reads-ct3-loc-3-priv reads-fms-loc-8 reads-fms-loc-8-priv) ;;
  audit) export DES_AUDIT=1
        list=(ct2-mono-1 ct2-loc-2 ct3-loc-3-priv fms-loc-8-priv loss10-ct2-loc-2 plan-ct2-loc-2) ;;
  cheat) # the supervisor nodes deviate at step 3; the plant's oracle and the audit must say so
        export DES_AUDIT=1 DES_IMAGE=docker-des:cheat EXPECT_DEVIATION=1
        docker image inspect docker-des:cheat >/dev/null 2>&1 || docker build --build-arg DES_CHEAT=3 -t docker-des:cheat .
        list=(ct2-loc-2 fms-loc-8) ;;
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
