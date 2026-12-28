#!/usr/bin/env bash
# =============================================================================
# run-all.sh — run groups of scenarios and tabulate them
# =============================================================================
#   scripts/run-all.sh                 base: ct2, ct3, FMS; monolithic, local modular, localized
#   scripts/run-all.sh plants          one container per plant component, its plant (encrypted) and controllers in it:
#                                      ct2 .. ct5, FMS (DES_PLANTS_IN_NODES=1, timers DES_UNCTRL_MS)
#   scripts/run-all.sh options         changed rows only; every node told every event
#   scripts/run-all.sh scale           the localized controllers on 1 node .. one node per controller
#   scripts/run-all.sh dualcore        two cores per plant unit (DES_CORES=2, two CPUs per container)
#   scripts/run-all.sh loss            frame loss (5 and 10 %)
#   scripts/run-all.sh plan            1000 steps of the planner, the stock topped up between events
#   scripts/run-all.sh reads           fingerprints of the cells after every step (scripts/analyze.py reads)
#   scripts/run-all.sh audit           runs whose every supervisor node is then audited (DES_AUDIT=1)
#   scripts/run-all.sh cheat           nodes built to deviate at step 3: the audit must find it
#   scripts/run-all.sh ct2-loc-2+priv ...  these scenarios (options: scripts/run.sh)
#   REPEAT=3 scripts/run-all.sh fms    every scenario 3 times
#
# Writes results/<timestamp>-<group>/: one folder per run (scripts/run.sh), and
# table.md / table.json over all of them (scripts/report.py --table).
# =============================================================================
set -euo pipefail
cd "$(dirname "$0")/.."

group=${1:-base}
case $group in
  base) list=(ct2-mono-1 ct2-lmod-2 ct2-loc-2 ct3-mono-1 ct3-lmod-2 ct3-loc-3 fms-lmod-7 fms-loc-8
              ct2-loc-2+priv ct3-loc-3+priv fms-loc-8+priv) ;;
  plants) list=(ct2-loc-pl-4 ct3-loc-pl-6 ct4-loc-pl-8 ct5-loc-pl-10 fms-loc-pl-8) ;;
  options) list=(ct2-loc-2+chg ct2-loc-2+all ct3-loc-3+chg ct3-loc-3+all fms-loc-8+chg fms-loc-8+all) ;;
  scale) list=(ct2-loc-2+n1 ct2-loc-2 ct2-loc-2+n5 ct3-loc-3+n1 ct3-loc-3 ct3-loc-3+n7
              fms-loc-8+n1 fms-loc-8+n2 fms-loc-8+n4 fms-loc-8 fms-loc-8+n16) ;;
  dualcore) list=(ct2-loc-2+dc ct2-loc-2+n5+dc ct3-loc-3+dc ct3-loc-3+n7+dc fms-loc-8+dc fms-loc-8+n16+dc) ;;
  loss) list=(ct2-loc-2+loss5 ct2-loc-2+loss10 ct3-loc-3+loss10+priv fms-loc-8+loss10+priv) ;;
  plan) list=(ct2-loc-2+plan+priv ct3-loc-3+plan+priv fms-loc-8+plan+priv ct3-mono-1+plan) ;;
  reads) list=(ct3-mono-1+reads ct3-loc-3+reads ct3-loc-3+reads+priv fms-loc-8+reads fms-loc-8+reads+priv) ;;
  reads-old) # the negative control of the reader's test: no fresh randomness in the stock, as before protocol 11
        export DES_IMAGE=docker-des:nofresh
        docker build -q --build-arg DES_NO_FRESH=1 -t docker-des:nofresh . >/dev/null
        list=(ct3-loc-3+reads+priv fms-loc-8+reads+priv) ;;
  audit) export DES_AUDIT=1
        list=(ct2-mono-1 ct2-loc-2 ct3-loc-3+priv fms-loc-8+priv ct2-loc-2+loss10 ct2-loc-2+plan+priv) ;;
  cheat) # the supervisor nodes deviate at step 3; the plant's oracle and the audit must say so
        export DES_AUDIT=1 DES_IMAGE=docker-des:cheat EXPECT_DEVIATION=1
        docker build -q --build-arg DES_CHEAT=3 -t docker-des:cheat . >/dev/null   # always: a stale image would run old tables
        list=(ct2-loc-2 fms-loc-8) ;;
  *)    list=("$@"); group=custom ;;
esac

grep -qs "^auditor " secrets/pubs || python3 scripts/make_keys.py secrets
docker image inspect docker-des:phe >/dev/null 2>&1 || docker compose build node0

dir="results/$(date +%Y%m%d-%H%M%S)-$group"
mkdir -p "$dir"
fails=0
for ((r = 1; r <= ${REPEAT:-1}; ++r)); do
    for s in "${list[@]}"; do
        echo "== [$r/${REPEAT:-1}] $s"
        QUIET=1 DES_RESULTS_DIR="$dir" scripts/run.sh "$s" > "$dir/.last.out" 2>&1 \
            || { fails=$((fails + 1)); tail -3 "$dir/.last.out"; }
        grep -E "^- step|^\*\*" "$dir/.last.out" || true
    done
done
rm -f "$dir/.last.out"
python3 scripts/report.py --table "$dir"
echo "== $fails run(s) with problems; everything in $dir"
