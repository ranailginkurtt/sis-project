# User Manual

The SIS command-line tool is run with `./sis` from the project folder.
Start the system first with `./scripts/start.sh` (see INSTALL.md).

## Commands

### Add a student

    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu

All five options are required.

### List all students

    ./sis list

Example output:

    ID      NAME           SURNAME        DEPT      EMAIL
    1001    Ali            Yilmaz         CSE       ali@school.edu

### Update a student

    ./sis update --id 1001 --email ali.yilmaz@school.edu
    ./sis update --id 1001 --name Mehmet --dept ME

Only the given fields are changed. At least one of `--name`, `--surname`,
`--dept`, `--email` is required.

### Delete a student

    ./sis delete --id 1001

## Input rules

| Field | Rule |
|---|---|
| `--id` | Only digits, greater than 0, at most 9 digits, must be unique |
| `--name`, `--surname`, `--dept` | Not empty, at most 50 characters |
| `--email` | Valid format (`user@domain.tld`), at most 100 characters, must be unique |

## Error messages and exit codes

| Exit code | Meaning | Example message |
|---|---|---|
| 0 | Success | `Student 1001 added.` |
| 1 | General error (connection, unknown command) | `Error: unknown command: foo` |
| 2 | Invalid input | `Error: email is not valid (example: ali@school.edu)` |
| 3 | Duplicate id or email | `Error: a student with this id or email already exists` |
| 4 | Student not found | `Error: no student with id 9999` |

## Transactions

Every add, update and delete runs inside a database transaction:
- on success the change is **committed**,
- if the student is not found, or an error happens (for example a duplicate email),
  the transaction is **rolled back** and nothing is changed.

## Logs

Every command is written to `logs/sis.log` with time, level and result:

    [2026-12-10 16:06:37] [INFO] add --id 2001 ... -> ok
    [2026-12-10 16:06:37] [ERROR] update --id 9999 --name X -> student not found

Times are in UTC. The `logs/` folder is not committed to Git.

## Scripts

| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits for it, builds the app |
| `scripts/status.sh` | Shows container, network, volume and database status |
| `scripts/stop.sh` | Removes containers and network, **keeps** the data volume |
| `scripts/reset.sh` | Removes everything, **including** the data volume |
| `scripts/test.sh` | Runs all unit and integration tests |
| `scripts/push.sh [version]` | Builds the image for amd64 and arm64 and pushes it to Docker Hub |

## Example session

    ./scripts/start.sh
    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
    ./sis list
    ./sis update --id 1001 --email ali.yilmaz@school.edu
    ./sis delete --id 1001
    ./scripts/stop.sh
