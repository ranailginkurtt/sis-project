#pragma once

#include <map>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

// Database operations for the students table.
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn);

    void add(const Student& s);
    std::vector<Student> listAll();

    // Updates only the given fields (keys: name, surname, department, email).
    // Returns false if no student has this id.
    bool update(int id, const std::map<std::string, std::string>& fields);

    // Returns false if no student has this id.
    bool remove(int id);

private:
    pqxx::connection& conn_;
};
