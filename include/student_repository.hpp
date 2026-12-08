#pragma once

#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

// Database operations for the students table.
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn);

    void add(const Student& s);
    std::vector<Student> listAll();

private:
    pqxx::connection& conn_;
};
