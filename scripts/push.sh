#!/usr/bin/env bash
# Builds the app image for amd64 + arm64 and pushes it to Docker Hub.
# Usage: ./scripts/push.sh [version]   (example: ./scripts/push.sh v0.1)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() { echo "[push.sh] $*"; }

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        log "FAILED with exit code $code (are you logged in? run: docker login)" >&2
    fi
}
trap on_exit EXIT

if [ ! -f "$ENV_FILE" ]; then
    log ".env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

VERSION="${1:-latest}"

log "Building and pushing $APP_IMAGE:$VERSION and :latest"
log "Platforms: linux/amd64, linux/arm64 (this can take a few minutes)"
docker buildx build \
    --platform linux/amd64,linux/arm64 \
    -t "$APP_IMAGE:$VERSION" \
    -t "$APP_IMAGE:latest" \
    --push \
    "$PROJECT_ROOT"

log "Done: https://hub.docker.com/r/$APP_IMAGE"
