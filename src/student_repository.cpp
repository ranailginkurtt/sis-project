#include "student_repository.hpp"

StudentRepository::StudentRepository(pqxx::connection& conn) : conn_(conn) {}

void StudentRepository::add(const Student& s) {
    pqxx::work tx(conn_);
    // $1..$5 are parameters: values are sent separately, so SQL injection is not possible
    tx.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        s.id, s.name, s.surname, s.department, s.email);
    tx.commit();
}

std::vector<Student> StudentRepository::listAll() {
    pqxx::read_transaction tx(conn_);
    pqxx::result rows = tx.exec(
        "SELECT id, name, surname, department, email FROM students ORDER BY id");

    std::vector<Student> students;
    for (const auto& row : rows) {
        Student s;
        s.id = row["id"].as<int>();
        s.name = row["name"].as<std::string>();
        s.surname = row["surname"].as<std::string>();
        s.department = row["department"].as<std::string>();
        s.email = row["email"].as<std::string>();
        students.push_back(s);
    }
    return students;
}
