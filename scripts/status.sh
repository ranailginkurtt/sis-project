#!/usr/bin/env bash
# Shows the status of the containers, network and volume.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        echo "[status.sh] FAILED with exit code $code" >&2
    fi
}
trap on_exit EXIT

if [ ! -f "$ENV_FILE" ]; then
    echo "[status.sh] .env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

echo "=== Containers ==="
docker ps -a --filter "name=^${DB_CONTAINER}$" \
    --format "table {{.Names}}\t{{.Status}}\t{{.Image}}"

echo
echo "=== Network ==="
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "$NETWORK_NAME: exists"
else
    echo "$NETWORK_NAME: missing"
fi

echo
echo "=== Volume ==="
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    echo "$VOLUME_NAME: exists"
else
    echo "$VOLUME_NAME: missing"
fi

echo
echo "=== Database ==="
if docker exec "$DB_CONTAINER" \
    pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
    echo "PostgreSQL: ready"
else
    echo "PostgreSQL: not ready"
fi
