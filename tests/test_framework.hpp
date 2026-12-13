#pragma once

// A very small test framework: TEST(...) registers a test,
// CHECK(...) records a failure, runAllTests() runs them.
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& allTests() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& failureCount() {
    static int count = 0;
    return count;
}

struct TestRegistrar {
    TestRegistrar(const std::string& name, std::function<void()> body) {
        allTests().push_back({name, std::move(body)});
    }
};

#define TEST(name)                                       \
    static void name();                                  \
    static TestRegistrar registrar_##name(#name, name);  \
    static void name()

#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) {                                                 \
            std::cerr << "  FAILED: " #condition " (line " << __LINE__ << ")\n"; \
            ++failureCount();                                               \
        }                                                                   \
    } while (0)

inline int runAllTests() {
    int failedTests = 0;
    for (const auto& test : allTests()) {
        int before = failureCount();
        try {
            test.body();
        } catch (const std::exception& e) {
            std::cerr << "  EXCEPTION: " << e.what() << "\n";
            ++failureCount();
        }
        bool passed = failureCount() == before;
        std::cout << (passed ? "[PASS] " : "[FAIL] ") << test.name << "\n";
        if (!passed) {
            ++failedTests;
        }
    }
    std::cout << allTests().size() - failedTests << "/" << allTests().size()
              << " tests passed\n";
    return failedTests == 0 ? 0 : 1;
}
