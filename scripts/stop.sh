#!/usr/bin/env bash
# Stops and removes the containers and the network.
# The volume is kept, so database data is not lost.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() { echo "[stop.sh] $*"; }

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        log "FAILED with exit code $code" >&2
    fi
}
trap on_exit EXIT

if [ ! -f "$ENV_FILE" ]; then
    log ".env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

# 1) Stop and remove the PostgreSQL container
if docker inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$DB_CONTAINER" >/dev/null
    log "Container $DB_CONTAINER removed"
else
    log "Container $DB_CONTAINER not found, skipping"
fi

# 2) Remove the network
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network rm "$NETWORK_NAME" >/dev/null
    log "Network $NETWORK_NAME removed"
else
    log "Network $NETWORK_NAME not found, skipping"
fi

log "Done. Volume $VOLUME_NAME was kept."
