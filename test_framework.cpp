/**
 * Template Method Pattern - Example 4: Test Framework
 * Implementation file
 */

#include "test_framework.hpp"
#include "compat.hpp"
#include <iostream>

namespace TestFramework {

// =============================================================================
// Utility Functions
// =============================================================================

constexpr std::string_view resultToString(TestResult result) {
    switch (result) {
        case TestResult::Passed:  return "PASSED";
        case TestResult::Failed:  return "FAILED";
        case TestResult::Skipped: return "SKIPPED";
        case TestResult::Error:   return "ERROR";
    }
    return "UNKNOWN";
}

// =============================================================================
// TestCase Base Class Implementation
// =============================================================================

TestCase::TestCase(std::string name) : testName_(std::move(name)) {}

TestResult TestCase::run() {
    std::cout << compat::format("\n[TEST] Running: {}\n", testName_);

    // Step 1: Check if test should be skipped
    if (shouldSkip()) {
        std::cout << "  [SKIP] Test skipped due to conditions.\n";
        return TestResult::Skipped;
    }

    // Step 2: Setup - prepare test environment
    try {
        std::cout << "  [SETUP] Preparing test environment...\n";
        setUp();
    } catch (const std::exception& e) {
        std::cout << compat::format("  [ERROR] Setup failed: {}\n", e.what());
        return TestResult::Error;
    }

    TestResult result = TestResult::Passed;

    // Step 3: Execute test and verify results
    try {
        // Execute the actual test logic
        runTest();

        // Verify results
        if (verify()) {
            std::cout << "  [VERIFY] Assertions passed.\n";
        } else {
            std::cout << "  [VERIFY] Assertions failed!\n";
            result = TestResult::Failed;
        }
    } catch (const std::exception& e) {
        std::cout << compat::format("  [ERROR] Test threw exception: {}\n", e.what());
        result = TestResult::Error;
    }

    // Step 4: Teardown - always runs, even if test failed
    try {
        std::cout << "  [TEARDOWN] Cleaning up...\n";
        tearDown();
    } catch (const std::exception& e) {
        std::cout << compat::format("  [WARNING] Teardown failed: {}\n", e.what());
    }

    // Step 5: Report result
    std::cout << compat::format("[TEST] {}: {}\n", testName_, resultToString(result));

    return result;
}

void TestCase::setUp() {
    // Default: nothing
}

void TestCase::tearDown() {
    // Default: nothing
}

bool TestCase::shouldSkip() const {
    return false;
}

// =============================================================================
// CalculatorUnitTest Implementation
// =============================================================================

CalculatorUnitTest::CalculatorUnitTest() : TestCase("Calculator.Add") {}

void CalculatorUnitTest::setUp() {
    result_ = 0;
    std::cout << "    Initializing calculator...\n";
}

void CalculatorUnitTest::runTest() {
    std::cout << "    Testing: 2 + 3 = ?\n";
    result_ = add(2, 3);
}

bool CalculatorUnitTest::verify() {
    bool passed = (result_ == 5);
    std::cout << compat::format("    Expected: 5, Got: {}\n", result_);
    return passed;
}

// =============================================================================
// DatabaseIntegrationTest Implementation
// =============================================================================

DatabaseIntegrationTest::DatabaseIntegrationTest() : TestCase("Database.Connection") {}

void DatabaseIntegrationTest::setUp() {
    std::cout << "    Connecting to test database...\n";
    std::cout << "    Creating test tables...\n";
    isConnected_ = true;
}

void DatabaseIntegrationTest::runTest() {
    std::cout << "    Executing: INSERT INTO users (name) VALUES ('test')\n";
    std::cout << "    Executing: SELECT * FROM users WHERE name = 'test'\n";
    rowsFound_ = 1;  // Simulated result
}

bool DatabaseIntegrationTest::verify() {
    std::cout << compat::format("    Verifying {} row(s) returned.\n", rowsFound_);
    return rowsFound_ == 1;
}

void DatabaseIntegrationTest::tearDown() {
    std::cout << "    Rolling back transaction...\n";
    std::cout << "    Closing database connection...\n";
    isConnected_ = false;
}

// =============================================================================
// ApiEndToEndTest Implementation
// =============================================================================

ApiEndToEndTest::ApiEndToEndTest() : TestCase("API.CreateUser") {}

void ApiEndToEndTest::setUp() {
    std::cout << "    Starting test server...\n";
    std::cout << "    Seeding database with test data...\n";
    serverRunning_ = true;
}

void ApiEndToEndTest::runTest() {
    std::cout << "    POST /api/users {\"name\": \"John\"}\n";
    std::cout << "    Response: 201 Created\n";
    statusCode_ = 201;
}

bool ApiEndToEndTest::verify() {
    std::cout << compat::format("    Verifying status code: {}\n", statusCode_);
    return statusCode_ == 201;
}

void ApiEndToEndTest::tearDown() {
    std::cout << "    Stopping test server...\n";
    std::cout << "    Cleaning up test data...\n";
    serverRunning_ = false;
}

bool ApiEndToEndTest::shouldSkip() const {
    return skipE2ETests_;
}

// =============================================================================
// TestSuite Implementation
// =============================================================================

void TestSuite::addTest(std::unique_ptr<TestCase> test) {
    tests_.push_back(std::move(test));
}

void TestSuite::runAll() {
    int passed = 0, failed = 0, skipped = 0, errors = 0;

    for (auto& test : tests_) {
        auto result = test->run();
        switch (result) {
            case TestResult::Passed:  ++passed; break;
            case TestResult::Failed:  ++failed; break;
            case TestResult::Skipped: ++skipped; break;
            case TestResult::Error:   ++errors; break;
        }
    }

    std::cout << "\n" << std::string(50, '-') << "\n";
    std::cout << "TEST SUMMARY\n";
    std::cout << compat::format("  Passed:  {}\n", passed);
    std::cout << compat::format("  Failed:  {}\n", failed);
    std::cout << compat::format("  Skipped: {}\n", skipped);
    std::cout << compat::format("  Errors:  {}\n", errors);
    std::cout << std::string(50, '-') << "\n";
}

// =============================================================================
// Demonstration
// =============================================================================

void demonstrate() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "EXAMPLE 4: Test Framework\n";
    std::cout << std::string(70, '=') << "\n";

    TestSuite suite;
    suite.addTest(std::make_unique<CalculatorUnitTest>());
    suite.addTest(std::make_unique<DatabaseIntegrationTest>());
    suite.addTest(std::make_unique<ApiEndToEndTest>());

    suite.runAll();
}

} // namespace TestFramework
