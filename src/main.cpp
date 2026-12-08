#include <exception>
#include <iostream>
#include <string>

#include "database.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: sis <add|list|update|delete> [options]\n";
        return 1;
    }
    std::string command = argv[1];

    try {
        Database db(Database::connectionStringFromEnv());
        db.initSchema();
        std::cout << "Connected to database: " << db.connection().dbname() << "\n";
        std::cout << "Command received: " << command << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
