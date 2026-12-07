# Student Information System (SIS)

A C++ command-line **Student Information System** that runs in Docker containers and stores data in PostgreSQL.
Individual term project for the **System Programming** course — Fenerbahçe University, Fall 2026.

## Features (planned)
- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL connection with **libpqxx**, transaction management (commit/rollback)
- Input validation, error handling and logging
- Unit and integration tests
- GitHub Actions CI

## Architecture
| Component | Description |
|---|---|
| `sis-postgres` | Official PostgreSQL container, data stored in a named volume |
| `sis-app` | C++ CLI application built from this repo's Dockerfile |
| `sis-network` | Private Docker bridge network between the two containers |

Containers are managed with **Bash scripts** — Docker Compose is not used.

## Project structure

    .
    ├── src/            # C++ source files
    ├── include/        # Header files
    ├── tests/          # Unit and integration tests
    ├── scripts/        # start.sh, stop.sh, reset.sh, status.sh, push.sh
    ├── CMakeLists.txt
    └── .env.example    # Environment variables template

## Quick start

    cp .env.example .env
    ./scripts/start.sh
    ./scripts/status.sh
    ./scripts/stop.sh
    ./scripts/reset.sh   # also deletes data

## Links
- Docker Hub: https://hub.docker.com/r/ranailginkurtt/sis-project-app
- Project board: https://github.com/users/ranailginkurtt/projects/1
- Wiki: https://github.com/ranailginkurtt/sis-project/wiki

## Author
Rana Ilgın Kurt — 230304011

## License
MIT
