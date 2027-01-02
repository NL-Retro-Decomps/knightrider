#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build the container and run a command in it, on this checkout.
# Usage: docker/run.sh [command...]       (default: tools/check.sh)
# Env:   TOOLCHAIN=folder with vs6sp3 (default: toolchain)
#        ORIG=folder with Knight Rider.exe (default: orig)
#        DOCKER_NETWORK=none to run without network access, as CI does
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLCHAIN="$(realpath "${TOOLCHAIN:-$ROOT/toolchain}")"
ORIG="$(realpath "${ORIG:-$ROOT/orig}")"
IMAGE="${IMAGE:-knightrider-build}"
# Run exactly what was built here: another build can give the name to its own image in the meantime.
IMAGE_ID="$(docker build -q -t "$IMAGE" -f "$ROOT/docker/Dockerfile" "$ROOT")"
# Rootless Docker (the CI runner) maps the container's root to the calling user, so root in the
# container can write the checkout. Otherwise run as the caller.
if docker info --format '{{join .SecurityOptions " "}}' 2> /dev/null | grep -q rootless; then
    USER_ARGS=(-u 0:0)
else
    USER_ARGS=(-u "$(id -u):$(id -g)")
fi
exec docker run --rm \
    --network "${DOCKER_NETWORK:-bridge}" \
    "${USER_ARGS[@]}" -e HOME=/tmp \
    -v "$ROOT:/work" \
    -v "$TOOLCHAIN:/toolchain:ro" \
    -v "$ORIG:/work/orig:ro" \
    "$IMAGE_ID" "$@"
