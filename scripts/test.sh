#!/usr/bin/env bash
# Runs unit and integration tests inside the app container.
# The system must be running first: ./scripts/start.sh
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() { echo "[test.sh] $*"; }

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        log "TESTS FAILED (exit code $code)" >&2
    fi
}
trap on_exit EXIT

if [ ! -f "$ENV_FILE" ]; then
    log ".env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

log "Building image with the latest code..."
docker build -q -t "$APP_IMAGE:latest" "$PROJECT_ROOT" >/dev/null

log "Running tests..."
DOCKER_CLI_HINTS=false docker run --rm \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    --workdir /app/build \
    --entrypoint ctest \
    "$APP_IMAGE:latest" --output-on-failure --verbose

log "All tests passed"
