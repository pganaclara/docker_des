# syntax=docker/dockerfile:1
# =============================================================================
# docker_des — one node of des_split per container
# =============================================================================
# The image carries one binary per supervisor header (engine/supervisor_data_*.h),
# all compiled from the same engine with the same settings; the container's
# environment says which problem, which deployment and which node it is
# (compose.yaml, scenarios.conf).
#
#   docker compose build            (or: docker build -t docker-des:phe .)
#
# Ubuntu 26.04 LTS because its libmbedtls-dev is 3.6.x, the LTS branch
# ESP-IDF 5.x, and so the Arduino-ESP32 core 3.x, builds the boards with.
# =============================================================================
ARG UBUNTU_IMAGE=ubuntu:26.04

# ---- build ------------------------------------------------------------------
FROM ${UBUNTU_IMAGE} AS build
RUN apt-get update \
 && apt-get install -y --no-install-recommends g++ libmbedtls-dev \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY engine/ engine/
COPY src/ src/
# The data headers and the transport are the files of PHE-SCT and esp32_crypto (docs/architecture.md, section 10).
RUN cd engine && sha256sum -c --quiet SHA256SUMS

# NIST P-192, P-224 or P-256 (every node of a cell must use the same).
ARG DES_CURVE=256
# A test of the audit only: the supervisor nodes deviate at this step
# (docker build --build-arg DES_CHEAT=3 -t docker-des:cheat .). Empty: honest.
ARG DES_CHEAT=""
# A test of the reads only: the stock without fresh randomness (scripts/run-all.sh reads-old).
ARG DES_NO_FRESH=""

# Per header: the node (des_node_*) and the auditor (des_audit_*); with the
# localized controllers (engine/supervisor_loc_*.h, tools/ultrades/localize.py) when the
# problem has them.
RUN set -eu; mkdir -p /out; pids=""; \
    for h in engine/supervisor_data_*.h; do \
      p=$(basename "$h" .h); p=${p#supervisor_data_}; \
      loc=""; [ -f "engine/supervisor_loc_${p}.h" ] && loc="-DDES_LOC_HEADER=\"supervisor_loc_${p}.h\""; \
      cheat=""; [ -n "$DES_CHEAT" ] && cheat="-DDES_TEST_CHEAT_STEP=$DES_CHEAT"; \
      [ -n "$DES_NO_FRESH" ] && cheat="$cheat -DDES_TEST_NO_FRESH"; \
      g++ -std=c++17 -O2 -Wall -Wextra -Iengine \
          -DDES_DATA_HEADER="\"supervisor_data_${p}.h\"" $loc $cheat -DDES_CURVE="$DES_CURVE" \
          -o "/out/des_node_${p}" src/des_container_main.cpp \
          -Wl,--wrap=mbedtls_ecp_mul -Wl,--wrap=mbedtls_ecp_muladd -l:libmbedcrypto.a -pthread & \
      pids="$pids $!"; \
      g++ -std=c++17 -O2 -Wall -Wextra -Iengine \
          -DDES_DATA_HEADER="\"supervisor_data_${p}.h\"" $loc -DDES_CURVE="$DES_CURVE" \
          -o "/out/des_audit_${p}" src/des_audit.cpp -l:libmbedcrypto.a -pthread & \
      pids="$pids $!"; \
    done; \
    for x in $pids; do wait "$x"; done; \
    { echo "DES_CURVE=$DES_CURVE"; echo "DES_CHEAT=$DES_CHEAT"; \
      echo "problems=$(cd /out && ls des_node_* | sed 's/des_node_//' | tr '\n' ' ')"; \
      echo "engine=$(sha256sum engine/des_split.h | cut -c1-16) audit=$(sha256sum src/des_audit.cpp | cut -c1-16)"; \
      echo "mbedtls=$(dpkg-query -W -f='${Version}' libmbedtls-dev)"; \
      echo "gxx=$(g++ -dumpfullversion)"; } > /out/BUILD_INFO; \
    cat /out/BUILD_INFO

# ---- runtime ----------------------------------------------------------------
FROM ${UBUNTU_IMAGE}
# Nothing to install: the binaries link mbedTLS statically.
RUN useradd --system --no-create-home --shell /usr/sbin/nologin des
COPY --from=build /out/ /opt/des/bin/
# des-entrypoint <node> (compose passes it as `command`; 0 = the plant): picks the binary of the
# problem and execs it, so that the node replaces the shell and receives docker's SIGTERM.
COPY --chmod=0755 <<'EOF' /usr/local/bin/des-entrypoint
#!/bin/sh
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
EOF
# The node needs no privilege at all.
USER des
# The multicast group port (engine/des_split.h).
EXPOSE 5079/udp
ENTRYPOINT ["des-entrypoint"]
