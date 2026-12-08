#include <exception>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>

#include "database.hpp"
#include "student_repository.hpp"
#include "validation.hpp"

namespace {

void printUsage() {
    std::cout << "Usage:\n"
              << "  sis add --id ID --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
              << "  sis list\n";
}

// Turns "--id 1001 --name Ali" into {"id": "1001", "name": "Ali"}.
std::map<std::string, std::string> parseOptions(int argc, char* argv[]) {
    std::map<std::string, std::string> options;
    for (int i = 2; i < argc; ++i) {
        std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
            throw std::invalid_argument("invalid option: " + key);
        }
        options[key.substr(2)] = argv[++i];
    }
    return options;
}

int cmdAdd(StudentRepository& repo, std::map<std::string, std::string>& opt) {
    Student s;
    std::string err = validateId(opt["id"], s.id);
    s.name = opt["name"];
    s.surname = opt["surname"];
    s.department = opt["dept"];
    s.email = opt["email"];
    if (err.empty()) {
        err = validateStudent(s);
    }
    if (!err.empty()) {
        std::cerr << "Error: " << err << "\n";
        return 2;
    }
    try {
        repo.add(s);
    } catch (const pqxx::unique_violation&) {
        std::cerr << "Error: a student with this id or email already exists\n";
        return 3;
    }
    std::cout << "Student " << s.id << " added.\n";
    return 0;
}

int cmdList(StudentRepository& repo) {
    auto students = repo.listAll();
    if (students.empty()) {
        std::cout << "No students found.\n";
        return 0;
    }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(15) << "NAME"
              << std::setw(15) << "SURNAME" << std::setw(10) << "DEPT" << "EMAIL\n";
    for (const auto& s : students) {
        std::cout << std::left << std::setw(8) << s.id << std::setw(15) << s.name
                  << std::setw(15) << s.surname << std::setw(10) << s.department
                  << s.email << "\n";
    }
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    std::string command = argv[1];

    try {
        auto options = parseOptions(argc, argv);
        Database db(Database::connectionStringFromEnv());
        db.initSchema();
        StudentRepository repo(db.connection());

        if (command == "add") {
            return cmdAdd(repo, options);
        }
        if (command == "list") {
            return cmdList(repo);
        }
        std::cerr << "Error: unknown command: " << command << "\n";
        printUsage();
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
