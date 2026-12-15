cmake_minimum_required(VERSION 3.16)
project(sis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find libpqxx (PostgreSQL C++ library) with pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

include_directories(include ${PQXX_INCLUDE_DIRS})

add_executable(sis
    src/main.cpp
    src/database.cpp
    src/validation.cpp
    src/student_repository.cpp
    src/logger.cpp)
target_link_libraries(sis ${PQXX_LIBRARIES})

# ---- Tests (run with ctest) ----
enable_testing()

add_executable(unit_tests tests/unit_tests.cpp src/validation.cpp)
add_test(NAME unit_tests COMMAND unit_tests)

add_executable(integration_tests
    tests/integration_tests.cpp
    src/database.cpp
    src/student_repository.cpp)
target_link_libraries(integration_tests ${PQXX_LIBRARIES})
add_test(NAME integration_tests COMMAND integration_tests)
