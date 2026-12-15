# Installation Guide

This guide explains how to install and run the Student Information System (SIS).

## 1. Requirements

| Tool | Notes |
|---|---|
| Docker | Docker Desktop (macOS / Windows) or Docker Engine (Linux). Must be running. |
| Git | To clone the repository |
| Bash | macOS and Linux terminals already have it |

You do **not** need a C++ compiler, CMake, libpqxx or PostgreSQL on your computer.
Everything is built and run inside Docker containers.
The app image works on both Intel/AMD (amd64) and Apple Silicon (arm64).

## 2. Get the code

    git clone https://github.com/ranailginkurtt/sis-project.git
    cd sis-project

## 3. Create the settings file

    cp .env.example .env

Open `.env` and change `POSTGRES_PASSWORD` to your own password.
`.env` is ignored by Git, so your password is never committed.

| Variable | Meaning |
|---|---|
| `POSTGRES_DB` | Database name |
| `POSTGRES_USER` / `POSTGRES_PASSWORD` | Database user and password |
| `DB_HOST` / `DB_PORT` | How the app reaches the database (container name and port) |
| `NETWORK_NAME` | Private Docker network |
| `VOLUME_NAME` | Named volume that keeps the data |
| `DB_CONTAINER` | PostgreSQL container name |
| `APP_IMAGE` | Docker Hub name of the app image |

## 4. Start the system

    ./scripts/start.sh

This script:
1. creates the network and the volume (only if they do not exist),
2. starts the PostgreSQL container,
3. waits until the database is ready (`pg_isready`),
4. builds the C++ app image and runs it once as a check.

It is safe to run more than once.

## 5. Check that it works

    ./scripts/status.sh
    ./sis list

`status.sh` should show the container as `Up`, the network and volume as `exists`
and PostgreSQL as `ready`.

## 6. Run the tests

    ./scripts/test.sh

Runs 10 unit tests and 7 integration tests inside a container.

## 7. Stop or reset

    ./scripts/stop.sh     # removes containers and network, keeps the data
    ./scripts/reset.sh    # removes everything, including all data

## Using the image from Docker Hub

The application image is public:

    docker pull ranailginkurtt/sis-project-app:latest

`start.sh` builds the image from the source code, so pulling is optional.

## Troubleshooting

| Problem | Solution |
|---|---|
| `Cannot connect to the Docker daemon` | Start Docker Desktop and wait until it is running |
| `.env not found` | Run `cp .env.example .env` |
| `PostgreSQL did not become ready` | Run `./scripts/status.sh`, then `./scripts/reset.sh` and `./scripts/start.sh` |
| `password authentication failed` | The volume was created with an old password: run `./scripts/reset.sh` (deletes data) and start again |
| `./sis: Permission denied` | Run `chmod +x sis scripts/*.sh` |
