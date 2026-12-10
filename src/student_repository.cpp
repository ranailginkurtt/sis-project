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

bool StudentRepository::update(int id, const std::map<std::string, std::string>& fields) {
    // Build "SET name = $1, email = $2 ..." only for the given fields.
    std::string sql = "UPDATE students SET ";
    pqxx::params params;
    int index = 1;
    for (const auto& [column, value] : fields) {
        if (index > 1) {
            sql += ", ";
        }
        sql += column + " = $" + std::to_string(index++);
        params.append(value);
    }
    sql += " WHERE id = $" + std::to_string(index);
    params.append(id);

    pqxx::work tx(conn_);
    pqxx::result r = tx.exec_params(sql, params);
    if (r.affected_rows() == 0) {
        tx.abort();  // rollback: nothing to change
        return false;
    }
    tx.commit();
    return true;
}

bool StudentRepository::remove(int id) {
    pqxx::work tx(conn_);
    pqxx::result r = tx.exec_params("DELETE FROM students WHERE id = $1", id);
    if (r.affected_rows() == 0) {
        tx.abort();  // rollback: nothing to delete
        return false;
    }
    tx.commit();
    return true;
}
