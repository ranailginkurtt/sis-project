// Unit tests: input validation (no database needed).
#include "test_framework.hpp"
#include "validation.hpp"

TEST(valid_id_is_accepted) {
    int id = 0;
    CHECK(validateId("1001", id).empty());
    CHECK(id == 1001);
}

TEST(id_with_letters_is_rejected) {
    int id = 0;
    CHECK(!validateId("12a", id).empty());
}

TEST(empty_or_zero_id_is_rejected) {
    int id = 0;
    CHECK(!validateId("", id).empty());
    CHECK(!validateId("0", id).empty());
}

TEST(too_long_id_is_rejected) {
    int id = 0;
    CHECK(!validateId("1234567890", id).empty());
}

TEST(valid_email_is_accepted) {
    CHECK(validateEmail("ali@school.edu").empty());
    CHECK(validateEmail("ali.yilmaz@stu.fbu.edu.tr").empty());
}

TEST(invalid_email_is_rejected) {
    CHECK(!validateEmail("bad-email").empty());
    CHECK(!validateEmail("ali@").empty());
    CHECK(!validateEmail("@school.edu").empty());
}

TEST(empty_text_is_rejected) {
    CHECK(!validateText("name", "").empty());
}

TEST(text_longer_than_50_is_rejected) {
    CHECK(!validateText("name", std::string(51, 'a')).empty());
    CHECK(validateText("name", std::string(50, 'a')).empty());
}

TEST(complete_student_is_valid) {
    Student s{1001, "Ali", "Yilmaz", "CSE", "ali@school.edu"};
    CHECK(validateStudent(s).empty());
}

TEST(student_without_department_is_invalid) {
    Student s{1001, "Ali", "Yilmaz", "", "ali@school.edu"};
    CHECK(!validateStudent(s).empty());
}

int main() {
    return runAllTests();
}
