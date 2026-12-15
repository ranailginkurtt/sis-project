#pragma once

#include <memory>
#include <string>

#include <pqxx/pqxx>

// Handles the connection to PostgreSQL.
class Database {
public:
    // Builds connection settings from environment variables
    // (DB_HOST, DB_PORT, POSTGRES_DB, POSTGRES_USER, POSTGRES_PASSWORD).
    static std::string connectionStringFromEnv();

    explicit Database(const std::string& connectionString);

    // Creates the students table if it does not exist yet.
    void initSchema();

    pqxx::connection& connection();

private:
    std::unique_ptr<pqxx::connection> conn_;
};
