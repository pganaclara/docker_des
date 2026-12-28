#!/usr/bin/env bash
# =============================================================================
# run.sh — run and summarise one scenario
# =============================================================================
#   scripts/run.sh fms-loc-8                          scenarios/fms-loc-8.env
#   scripts/run.sh fms-loc-8+priv+loss10              the same with options, in any order:
#       priv     every cell re-randomized at every step, constant work, stock of one step
#       chg      only the rows of the controllers that the event moved
#       all      every node is told every event
#       dc       two threads per plant unit, two processors per container
#       nK       the controllers on K nodes (1 .. one per controller)
#       lossP    P % of the received frames dropped
#       plan     1000 events of the planner, the stock topped up between events
#       reads    the reader of a node's whole memory (scripts/linkability.py)
#   DRY=1 scripts/run.sh ...                          only print the variables
#   QUIET=1 scripts/run.sh ct2-mono-1                 no live log, summary only
#   DES_BUILD=1 scripts/run.sh ...                    build the image first
#   DES_RESULTS_DIR=dir scripts/run.sh ...            write under dir/ instead of results/
#   DES_AUDIT=1 scripts/run.sh ...                    the plant keeps its transcript (run.bin) and,
#                                                     after the run, des_audit checks every
#                                                     supervisor node from its seed (audit_nodeK.txt)
#   VAR=value scripts/run.sh ...                      override a variable of the scenario
#
# Starts node0 (the plant) .. nodeM (M = DES_SUP_NODES of the scenario), waits
# for every container to exit, then writes to results/<timestamp>-<scenario>/:
#   nodeK.log      the node's full log
#   nodeK.exit     its exit status
#   scenario.env   the scenario, with the variables actually used
#   summary.md     table and verdict (scripts/summarize.py)
#   summary.json   the same, machine-readable
# Exit status: summarize.py's — 0 when every decision matched and no node halted.
# =============================================================================
set -euo pipefail
cd "$(dirname "$0")/.."

name=$(basename "${1:?usage: scripts/run.sh <scenario>[+option...]}" .env)
IFS=+ read -ra options <<< "$name"
scenario=scenarios/${options[0]}.env
[[ -f $scenario ]] || { echo "no such scenario: $scenario" >&2; exit 2; }

# The scenario, then whatever the caller set on the command line wins.
vars=(DES_PROBLEM DES_FAMILY DES_SUP_NODES DES_NODE_MAP DES_STEPS DES_SEED DES_POOL_STEPS DES_RERAND
      DES_CONSTWORK DES_CHANGED_ROWS DES_LOCAL_EVENTS DES_SIGN_EVERY DES_PLANTS_IN_NODES DES_UNCTRL_MS DES_CORES DES_DUMP DES_IMAGE DES_EMU_MUL_MS DES_EMU_ADD_MS DES_EMU_ROW_MS DES_EMU_ADDJ_MS DES_EMU_ZT_MS DES_EMU_RR_MS DES_PACE_US
      DES_LOSS_PCT DES_LINGER_MS DES_RUN_TIMEOUT_S DES_CPUS)
declare -A over=()
for v in "${vars[@]}"; do [[ -n ${!v+x} ]] && over[$v]=${!v}; done
set -a; source "$scenario"
for o in "${options[@]:1}"; do
    case $o in
      priv)  DES_RERAND=1 DES_CONSTWORK=1 ;;
      chg)   DES_CHANGED_ROWS=1 ;;
      all)   DES_LOCAL_EVENTS=0 ;;
      dc)    DES_CORES=2 DES_CPUS=2 ;;
      reads) DES_DUMP=1 ;;
      plan)  DES_STEPS=1000 DES_POOL_STEPS=20
             case $DES_PROBLEM in cluster_tool_2) DES_SEED=11 ;; cluster_tool_3) DES_SEED=12 ;; *) DES_SEED=17 ;; esac ;;
      loss[0-9]*) DES_LOSS_PCT=${o#loss} ;;
      n[0-9]*) DES_SUP_NODES=${o#n}
             if (( DES_SUP_NODES > 4 )); then DES_NODE_MAP=$(seq -s, "$DES_SUP_NODES"); fi ;;
      *) echo "no such option: $o" >&2; exit 2 ;;
    esac
done
[[ ${DES_STEPS:-0} == 1000 && ${DES_RERAND:-0} == 1 ]] && DES_POOL_STEPS=1
set +a
for v in "${!over[@]}"; do export "$v=${over[$v]}"; done
M=${DES_SUP_NODES:?the scenario does not set DES_SUP_NODES}
(( M >= 1 && M <= 16 )) || { echo "compose.yaml defines node0..node16: DES_SUP_NODES must be 1..16" >&2; exit 2; }

grep -qs "^auditor " secrets/pubs || python3 scripts/make_keys.py secrets

if [[ ${DRY:-0} == 1 ]]; then for v in "${vars[@]}"; do [[ -n ${!v+x} ]] && echo "$v=${!v}"; done; exit 0; fi

out="${DES_RESULTS_DIR:-results}/$(date +%Y%m%d-%H%M%S)-$name"
mkdir -p "$out"
{ for v in "${vars[@]}" EXPECT_DEVIATION; do [[ -n ${!v+x} ]] && echo "$v=${!v}"; done; } > "$out/scenario.env"

services=()
for ((k = 0; k <= M; ++k)); do services+=("node$k"); done
dc=(docker compose)
if [[ ${DES_AUDIT:-0} == 1 ]]; then
    chmod 777 "$out"                        # the container's unprivileged user writes the transcript
    export DES_REC_DIR=$(cd "$out" && pwd) DES_RECORD=/rec/run.bin
fi

if [[ ${DES_BUILD:-0} == 1 ]] || ! docker image inspect "${DES_IMAGE:-docker-des:phe}" >/dev/null 2>&1; then
    echo "== build"
    "${dc[@]}" build node0
fi
"${dc[@]}" down --remove-orphans >/dev/null 2>&1 || true

echo "== run $name: ${services[*]}"
if [[ ${QUIET:-0} == 1 ]]; then
    "${dc[@]}" up --no-build --detach "${services[@]}" >/dev/null 2>&1
    "${dc[@]}" wait "${services[@]}" >/dev/null 2>&1 || true
else
    # Attached: interleaved, prefixed logs; returns when every node has exited.
    "${dc[@]}" up --no-build "${services[@]}" || true
fi

for s in "${services[@]}"; do
    "${dc[@]}" logs --no-color --no-log-prefix "$s" > "$out/$s.log" 2>&1 || true
    cid=$("${dc[@]}" ps -aq "$s")
    docker inspect -f '{{.State.ExitCode}}' "$cid" > "$out/$s.exit" 2>/dev/null || echo 255 > "$out/$s.exit"
done
docker run --rm --entrypoint cat docker-des:phe /opt/des/bin/BUILD_INFO > "$out/BUILD_INFO" 2>/dev/null || true
"${dc[@]}" down --remove-orphans >/dev/null 2>&1 || true

# The audit: every supervisor node redone from its seed (printed in its summary,
# for the auditor) and the plant's transcript.
if [[ ${DES_AUDIT:-0} == 1 && -s $out/run.bin ]]; then
    envs=()
    for v in DES_FAMILY DES_SUP_NODES DES_NODE_MAP DES_STEPS DES_SEED DES_POOL_STEPS DES_RERAND DES_CONSTWORK \
             DES_CHANGED_ROWS DES_LOCAL_EVENTS DES_SIGN_EVERY DES_PLANTS_IN_NODES DES_UNCTRL_MS; do envs+=(-e "$v=${!v:-}"); done
    for ((k = 1; k <= M; ++k)); do
        seed=$(sed -n 's/.*seed \([0-9a-f]\{64\}\).*/\1/p' "$out/node$k.log" | head -1)
        [[ -n $seed ]] || { echo "node $k printed no seed" > "$out/audit_node$k.txt"; continue; }
        docker run --rm --entrypoint "/opt/des/bin/des_audit_${DES_PROBLEM}" "${envs[@]}" \
            -e DES_PUBS_FILE=/pubs -v "$PWD/secrets/pubs:/pubs:ro" -e DES_AUDITOR_KEY_FILE=/auditor -v "$PWD/secrets/auditor:/auditor:ro" -v "$DES_REC_DIR:/rec:ro" \
            docker-des:phe /rec/run.bin "$k" "$seed" > "$out/audit_node$k.txt" 2>&1 || true
        grep -h "audit-result\|DEVIATION" "$out/audit_node$k.txt" | head -5
    done
fi

python3 scripts/summarize.py "$out"
