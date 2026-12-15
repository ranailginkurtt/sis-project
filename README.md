# Student Information System (SIS)

![CI](https://github.com/ranailginkurtt/sis-project/actions/workflows/ci.yml/badge.svg)

A C++ command-line **Student Information System** that runs in Docker containers and stores data in PostgreSQL.
Individual term project for the **System Programming** course — Fenerbahçe University, Fall 2026.

## Features
- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL connection with **libpqxx**, parameterized queries (no SQL injection)
- Transactions: commit on success, rollback on errors
- Input validation and clear error messages
- Logging of every operation to `logs/sis.log`
- 17 tests: 10 unit + 7 integration (`./scripts/test.sh`)
- GitHub Actions CI: shellcheck, build + tests with PostgreSQL, Docker build
- Multi-arch Docker image (amd64 + arm64) on Docker Hub

## Architecture
| Component | Description |
|---|---|
| `sis-postgres` | Official PostgreSQL container, data stored in the named volume `sis-pgdata` |
| `sis-project-app` | C++ CLI application built from this repo's Dockerfile |
| `sis-network` | Private Docker bridge network between the two containers |

Containers are managed with **Bash scripts** — Docker Compose is not used.

## Project structure

    .
    ├── src/                  # C++ source files
    ├── include/              # Header files
    ├── tests/                # Unit and integration tests
    ├── scripts/              # start, stop, status, reset, test, push
    ├── sis                   # Runs the CLI in a container
    ├── Dockerfile
    ├── CMakeLists.txt
    ├── .env.example          # Environment variables template
    └── .github/workflows/    # GitHub Actions CI

## Quick start

    cp .env.example .env
    ./scripts/start.sh
    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
    ./sis list
    ./scripts/test.sh
    ./scripts/stop.sh

## Documentation
- [INSTALL.md](INSTALL.md) — installation and setup
- [MANUAL.md](MANUAL.md) — commands, input rules, error codes, logs

## Links
- Docker Hub: https://hub.docker.com/r/ranailginkurtt/sis-project-app
- Project board: https://github.com/users/ranailginkurtt/projects/1
- Wiki: https://github.com/ranailginkurtt/sis-project/wiki

## Author
Rana Ilgın Kurt — 230304011

## License
MIT
