#pragma once

#include <string>

#include "student.hpp"

// Input validation helpers. Each returns an error message,
// or an empty string when the value is valid.
std::string validateId(const std::string& text, int& idOut);
std::string validateText(const std::string& field, const std::string& value);
std::string validateEmail(const std::string& email);
std::string validateStudent(const Student& s);
