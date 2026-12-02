#!/usr/bin/env bash
# Stops and removes the containers and the network.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        echo "[stop.sh] Failed with exit code $code" >&2
    fi
}
trap on_exit EXIT

if [ ! -f "$PROJECT_ROOT/.env" ]; then
    echo "[stop.sh] .env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$PROJECT_ROOT/.env"

echo "[stop.sh] TODO: stop and remove containers"
echo "[stop.sh] TODO: remove network $NETWORK_NAME"
