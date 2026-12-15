#include "database.hpp"

#include <cstdlib>
#include <stdexcept>

namespace {

// Reads an environment variable; throws if it is missing.
std::string requireEnv(const char* name) {
    const char* value = std::getenv(name);
    if (value == nullptr || std::string(value).empty()) {
        throw std::runtime_error(std::string("Missing environment variable: ") + name);
    }
    return value;
}

}  // namespace

std::string Database::connectionStringFromEnv() {
    return "host=" + requireEnv("DB_HOST") +
           " port=" + requireEnv("DB_PORT") +
           " dbname=" + requireEnv("POSTGRES_DB") +
           " user=" + requireEnv("POSTGRES_USER") +
           " password=" + requireEnv("POSTGRES_PASSWORD");
}

Database::Database(const std::string& connectionString)
    : conn_(std::make_unique<pqxx::connection>(connectionString)) {}

void Database::initSchema() {
    pqxx::work tx(*conn_);
    tx.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id         INTEGER PRIMARY KEY,"
        "  name       VARCHAR(50)  NOT NULL,"
        "  surname    VARCHAR(50)  NOT NULL,"
        "  department VARCHAR(50)  NOT NULL,"
        "  email      VARCHAR(100) NOT NULL UNIQUE"
        ")");
    tx.commit();
}

pqxx::connection& Database::connection() {
    return *conn_;
}
