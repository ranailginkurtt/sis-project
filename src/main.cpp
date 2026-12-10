#include <exception>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>

#include "database.hpp"
#include "logger.hpp"
#include "student_repository.hpp"
#include "validation.hpp"

namespace {

void printUsage() {
    std::cout << "Usage:\n"
              << "  sis add --id ID --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
              << "  sis list\n"
              << "  sis update --id ID [--name N] [--surname S] [--dept D] [--email E]\n"
              << "  sis delete --id ID\n";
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

int cmdUpdate(StudentRepository& repo, std::map<std::string, std::string>& opt) {
    int id = 0;
    std::string err = validateId(opt["id"], id);
    if (!err.empty()) {
        std::cerr << "Error: " << err << "\n";
        return 2;
    }
    // Collect and validate only the fields the user gave.
    std::map<std::string, std::string> fields;
    const std::map<std::string, std::string> optionToColumn = {
        {"name", "name"}, {"surname", "surname"}, {"dept", "department"}, {"email", "email"}};
    for (const auto& [option, column] : optionToColumn) {
        auto it = opt.find(option);
        if (it == opt.end()) {
            continue;
        }
        err = (option == "email") ? validateEmail(it->second) : validateText(option, it->second);
        if (!err.empty()) {
            std::cerr << "Error: " << err << "\n";
            return 2;
        }
        fields[column] = it->second;
    }
    if (fields.empty()) {
        std::cerr << "Error: nothing to update (give --name, --surname, --dept or --email)\n";
        return 2;
    }
    try {
        if (!repo.update(id, fields)) {
            std::cerr << "Error: no student with id " << id << "\n";
            return 4;
        }
    } catch (const pqxx::unique_violation&) {
        std::cerr << "Error: this email is already used by another student\n";
        return 3;
    }
    std::cout << "Student " << id << " updated.\n";
    return 0;
}

int cmdDelete(StudentRepository& repo, std::map<std::string, std::string>& opt) {
    int id = 0;
    std::string err = validateId(opt["id"], id);
    if (!err.empty()) {
        std::cerr << "Error: " << err << "\n";
        return 2;
    }
    if (!repo.remove(id)) {
        std::cerr << "Error: no student with id " << id << "\n";
        return 4;
    }
    std::cout << "Student " << id << " deleted.\n";
    return 0;
}

// Short description of each exit code, used in the log.
std::string describe(int code) {
    switch (code) {
        case 0: return "ok";
        case 2: return "invalid input";
        case 3: return "duplicate id or email";
        case 4: return "student not found";
        default: return "error";
    }
}

// Joins the command line into one string, e.g. "update --id 1001 --name Ali".
std::string joinArgs(int argc, char* argv[]) {
    std::string line;
    for (int i = 1; i < argc; ++i) {
        if (i > 1) {
            line += " ";
        }
        line += argv[i];
    }
    return line;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    std::string command = argv[1];
    std::string line = joinArgs(argc, argv);
    int code = 1;

    try {
        auto options = parseOptions(argc, argv);
        Database db(Database::connectionStringFromEnv());
        db.initSchema();
        StudentRepository repo(db.connection());

        if (command == "add") {
            code = cmdAdd(repo, options);
        } else if (command == "list") {
            code = cmdList(repo);
        } else if (command == "update") {
            code = cmdUpdate(repo, options);
        } else if (command == "delete") {
            code = cmdDelete(repo, options);
        } else {
            std::cerr << "Error: unknown command: " << command << "\n";
            printUsage();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        logEvent("ERROR", line + " -> " + e.what());
        return 1;
    }

    logEvent(code == 0 ? "INFO" : "ERROR", line + " -> " + describe(code));
    return code;
}
