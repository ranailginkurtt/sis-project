#include "validation.hpp"

#include <regex>

std::string validateId(const std::string& text, int& idOut) {
    if (text.empty() || text.size() > 9) {
        return "id must be a positive number (max 9 digits)";
    }
    for (char c : text) {
        if (c < '0' || c > '9') {
            return "id must contain only digits";
        }
    }
    idOut = std::stoi(text);
    if (idOut <= 0) {
        return "id must be greater than 0";
    }
    return "";
}

std::string validateText(const std::string& field, const std::string& value) {
    if (value.empty()) {
        return field + " must not be empty";
    }
    if (value.size() > 50) {
        return field + " must be at most 50 characters";
    }
    return "";
}

std::string validateEmail(const std::string& email) {
    static const std::regex pattern(R"([A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,})");
    if (email.size() > 100 || !std::regex_match(email, pattern)) {
        return "email is not valid (example: ali@school.edu)";
    }
    return "";
}

std::string validateStudent(const Student& s) {
    std::string err;
    if (!(err = validateText("name", s.name)).empty()) return err;
    if (!(err = validateText("surname", s.surname)).empty()) return err;
    if (!(err = validateText("dept", s.department)).empty()) return err;
    return validateEmail(s.email);
}
