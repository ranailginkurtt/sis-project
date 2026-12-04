#!/usr/bin/env bash
# Starts the Student Information System:
# network + volume + PostgreSQL container + C++ app image.
# Safe to run many times (idempotent).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

log() { echo "[start.sh] $*"; }

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        log "FAILED with exit code $code" >&2
    fi
}
trap on_exit EXIT

# 1) Load settings from .env
if [ ! -f "$ENV_FILE" ]; then
    log ".env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

# 2) Network (create only if missing)
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    log "Network $NETWORK_NAME already exists"
else
    docker network create "$NETWORK_NAME" >/dev/null
    log "Network $NETWORK_NAME created"
fi

# 3) Volume (create only if missing)
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    log "Volume $VOLUME_NAME already exists"
else
    docker volume create "$VOLUME_NAME" >/dev/null
    log "Volume $VOLUME_NAME created"
fi

# 4) PostgreSQL container
state="$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER" 2>/dev/null || echo missing)"
if [ "$state" = "true" ]; then
    log "Container $DB_CONTAINER already running"
elif [ "$state" = "false" ]; then
    docker start "$DB_CONTAINER" >/dev/null
    log "Container $DB_CONTAINER started again"
else
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        --env-file "$ENV_FILE" \
        -v "$VOLUME_NAME":/var/lib/postgresql \
        postgres:latest >/dev/null
    log "Container $DB_CONTAINER created"
fi

# 5) Wait until PostgreSQL accepts connections
log "Waiting for PostgreSQL..."
ready=false
for _ in $(seq 1 30); do
    if docker exec "$DB_CONTAINER" \
        pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        ready=true
        break
    fi
    sleep 1
done
if [ "$ready" != "true" ]; then
    log "PostgreSQL did not become ready in 30 seconds" >&2
    exit 1
fi
log "PostgreSQL is ready"

# 6) Build the C++ application image
log "Building image $APP_IMAGE:latest..."
docker build -q -t "$APP_IMAGE:latest" "$PROJECT_ROOT" >/dev/null
log "Image built"

# 7) Run the app container once on the same network (smoke test)
docker run --rm \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    "$APP_IMAGE:latest" list

log "Done. System is up."
