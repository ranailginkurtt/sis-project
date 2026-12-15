// Integration tests: real PostgreSQL through StudentRepository.
// Uses ids 900001+ and deletes them, so real data is not touched.
#include "database.hpp"
#include "student_repository.hpp"
#include "test_framework.hpp"

namespace {

Database& db() {
    static Database database(Database::connectionStringFromEnv());
    return database;
}

StudentRepository repo() {
    return StudentRepository(db().connection());
}

bool exists(int id) {
    for (const auto& s : repo().listAll()) {
        if (s.id == id) {
            return true;
        }
    }
    return false;
}

void cleanup() {
    for (int id = 900001; id <= 900010; ++id) {
        repo().remove(id);
    }
}

}  // namespace

TEST(add_then_list_contains_student) {
    cleanup();
    repo().add({900001, "Test", "User", "CSE", "t900001@test.edu"});
    CHECK(exists(900001));
    cleanup();
}

TEST(duplicate_id_throws_unique_violation) {
    cleanup();
    repo().add({900002, "Test", "User", "CSE", "t900002@test.edu"});
    bool thrown = false;
    try {
        repo().add({900002, "Other", "User", "CSE", "other900002@test.edu"});
    } catch (const pqxx::unique_violation&) {
        thrown = true;
    }
    CHECK(thrown);
    cleanup();
}

TEST(update_changes_only_given_field) {
    cleanup();
    repo().add({900003, "Test", "User", "CSE", "t900003@test.edu"});
    CHECK(repo().update(900003, {{"email", "new900003@test.edu"}}));
    for (const auto& s : repo().listAll()) {
        if (s.id == 900003) {
            CHECK(s.email == "new900003@test.edu");
            CHECK(s.name == "Test");
        }
    }
    cleanup();
}

TEST(update_unknown_id_returns_false) {
    cleanup();
    CHECK(!repo().update(900009, {{"name", "Nobody"}}));
}

TEST(delete_removes_student) {
    cleanup();
    repo().add({900004, "Test", "User", "CSE", "t900004@test.edu"});
    CHECK(repo().remove(900004));
    CHECK(!exists(900004));
}

TEST(delete_unknown_id_returns_false) {
    cleanup();
    CHECK(!repo().remove(900009));
}

TEST(failed_update_rolls_back) {
    cleanup();
    repo().add({900005, "A", "User", "CSE", "a900005@test.edu"});
    repo().add({900006, "B", "User", "CSE", "b900006@test.edu"});
    bool thrown = false;
    try {
        // email already used by 900005 -> must fail and change nothing
        repo().update(900006, {{"name", "Changed"}, {"email", "a900005@test.edu"}});
    } catch (const pqxx::unique_violation&) {
        thrown = true;
    }
    CHECK(thrown);
    for (const auto& s : repo().listAll()) {
        if (s.id == 900006) {
            CHECK(s.name == "B");  // name was not changed: rollback worked
        }
    }
    cleanup();
}

int main() {
    db().initSchema();
    return runAllTests();
}
