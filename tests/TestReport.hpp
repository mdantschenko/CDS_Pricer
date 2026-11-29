#pragma once
#include <functional>
#include <iostream>
#include <string>

namespace cds {

class TestReport {
    int failedTests;
    std::string currentTest;
    std::vector<std::string> currentFailures;

public:
    TestReport() : failedTests(0) {}

    void beginTest(const std::string& name) {
        currentTest = name;
        currentFailures.clear();
    }

    void expectNear(const std::string& what, double actual, double expected, double tolerance) {
        bool isNear = std::abs(actual - expected) <= tolerance;
        check(what, isNear, "expected " + std::to_string(expected) + ", got " + std::to_string(actual));
    }

    void expectTrue(const std::string& what, bool condition) {
        check(what, condition, "is false");
    }

    void expectErrorMentioning(const std::string& what, const std::string& expectedText,
                               const std::function<void()>& action) {
        try {
            action();
            check(what, false, "no error was thrown");
        } catch (const std::exception& error) {
            std::string message = error.what();
            bool mentionsText = message.find(expectedText) != std::string::npos;
            check(what, mentionsText, "error message was: " + message);
        }
    }

    void endTest() {
        bool passed = currentFailures.empty();
        std::cout << (passed ? "PASS " : "FAIL ") << currentTest << std::endl;
        for (const std::string& failure : currentFailures)
            std::cout << "     " << failure << std::endl;
        if (!passed)
            ++failedTests;
    }

    int exitCode() const {
        std::cout << (failedTests == 0 ? "All tests passed" : std::to_string(failedTests) + " test(s) failed")
                  << std::endl;
        return failedTests == 0 ? 0 : 1;
    }

private:
    void check(const std::string& what, bool passed, const std::string& failureDetail) {
        if (!passed)
            currentFailures.push_back(what + ": " + failureDetail);
    }
};

}
