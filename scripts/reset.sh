#!/usr/bin/env bash
# Removes everything: containers, network AND the data volume.
# WARNING: all database data is deleted.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() { echo "[reset.sh] $*"; }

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

# 1) Remove containers and network (reuse stop.sh)
"$SCRIPT_DIR/stop.sh"

# 2) Remove the data volume
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    docker volume rm "$VOLUME_NAME" >/dev/null
    log "Volume $VOLUME_NAME removed (all data deleted)"
else
    log "Volume $VOLUME_NAME not found, skipping"
fi

log "Done. Everything is clean."
