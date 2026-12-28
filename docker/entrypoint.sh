#!/bin/sh
# =============================================================================
# des-entrypoint — start one node of des_split inside its container
# =============================================================================
#   des-entrypoint <node>        (compose passes it as `command`; 0 = the plant)
#
# Picks the binary of the problem ($DES_PROBLEM, one binary per supervisor
# header) and execs it, so the node replaces the shell and receives docker's
# SIGTERM. The image runs as the unprivileged user `des` (Dockerfile).
# =============================================================================
set -eu

node="${1:-${DES_NODE:-}}"
problem="${DES_PROBLEM:-cluster_tool_2}"
if [ -z "$node" ]; then
    echo "usage: des-entrypoint <node>" >&2
    exit 3
fi
bin="/opt/des/bin/des_node_${problem}"
if [ ! -x "$bin" ]; then
    echo "this image has no binary for the problem ${problem}:" >&2
    cat /opt/des/bin/BUILD_INFO >&2
    exit 3
fi
exec "$bin" "$node"
