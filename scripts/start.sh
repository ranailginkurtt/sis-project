#!/usr/bin/env bash
# Starts the Student Information System (PostgreSQL + C++ app containers).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

on_exit() {
    local code=$?
    if [ "$code" -ne 0 ]; then
        echo "[start.sh] Failed with exit code $code" >&2
    fi
}
trap on_exit EXIT

if [ ! -f "$PROJECT_ROOT/.env" ]; then
    echo "[start.sh] .env not found. Run: cp .env.example .env" >&2
    exit 1
fi
# shellcheck source=/dev/null
source "$PROJECT_ROOT/.env"

echo "[start.sh] TODO: create network $NETWORK_NAME"
echo "[start.sh] TODO: create volume $VOLUME_NAME"
echo "[start.sh] TODO: start PostgreSQL container $DB_CONTAINER"
echo "[start.sh] TODO: wait for database with pg_isready"
echo "[start.sh] TODO: build and run $APP_IMAGE"
