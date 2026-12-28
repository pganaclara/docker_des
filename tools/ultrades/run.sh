#!/usr/bin/env bash
# =============================================================================
# run.sh — set up UltraDES (.NET 8 + UltraDES-Python) and make the localized
# controllers: tools/ultrades/run.sh [problem ...] [--budget N]
# With --header first, makes engine/supervisor_data_<problem>.h instead, with
# the cells of the PHE-SCT notebook: tools/ultrades/run.sh --header <problem>
# [--no-reduced] (make_header.py).
# =============================================================================
# Installs, the first time, the .NET 8 runtime (apt: dotnet-runtime-8.0) and a
# virtual environment in tools/ultrades/.venv with UltraDES-Python 0.0.6 (the
# version of the PHE-SCT notebook) and IPython < 9 (UltraDES-Python imports
# IPython.core.display.display, which IPython 9 removed). Then runs localize.py.
# =============================================================================
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v dotnet >/dev/null 2>&1; then
    sudo apt-get update -qq && sudo DEBIAN_FRONTEND=noninteractive apt-get install -y -qq dotnet-runtime-8.0
fi
if [[ ! -x .venv/bin/python ]]; then
    python3 -m venv .venv
    .venv/bin/pip install -q "ipython<9" \
        https://github.com/lacsed/UltraDES-Python/releases/download/0.0.6/ultrades_python-0.0.6-py3-none-any.whl
fi
export DOTNET_ROOT=${DOTNET_ROOT:-$(dirname "$(readlink -f "$(command -v dotnet)")")}
export PYTHONNET_RUNTIME=coreclr
if [[ "${1:-}" == --header ]]; then shift; script=make_header.py; else script=localize.py; fi
.venv/bin/python "$script" "$@" 2>&1 | grep -v "IPython.core.display.Javascript"
