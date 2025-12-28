/**
 * Template Method Pattern (GoF) - Example 4: Test Framework
 * ==========================================================
 *
 * WHY TEMPLATE METHOD (not Strategy)?
 * ------------------------------------
 * This example demonstrates a FIXED TEST LIFECYCLE: setup -> test -> verify -> teardown
 *
 * Template Method is the right choice here because:
 * 1. GUARANTEED CLEANUP - tearDown() MUST run even if test fails (try/finally pattern)
 *    The base class enforces this - subclasses can't accidentally skip cleanup
 * 2. CONSISTENT LIFECYCLE - all tests follow the exact same execution pattern
 * 3. The framework CONTROLS the flow, not the individual test
 * 4. Skip conditions, result reporting, and exception handling are centralized
 * 5. Real frameworks (JUnit, Google Test, pytest) all use this pattern
 *
 * Why NOT Strategy Pattern here?
 * - Test lifecycle phases are inseparable (setup must pair with teardown)
 * - The framework MUST control execution order, not the test author
 * - Resource cleanup must be guaranteed by the framework
 * - Can't swap setUp() independently (what would that even mean?)
 *
 * CONTRAST: Strategy WOULD be better for:
 * - Assertion libraries (different ways to verify results)
 * - Test reporters (console, HTML, XML output)
 * - Test selectors (run by name, tag, or path)
 * Because those are INDEPENDENT concerns that can be mixed and matched.
 *
 * This is THE classic Template Method example from GoF:
 * "Test frameworks like JUnit use Template Method to allow developers
 * to fill in the test-specific logic while the framework handles the
 * common test execution protocol."
 *
 * GoF Classification:
 * - AbstractClass: TestCase
 * - ConcreteClass: CalculatorUnitTest, DatabaseIntegrationTest, ApiEndToEndTest
 * - Template Method: run()
 * - Primitive Operations: runTest(), verify()
 * - Hook Operations: setUp(), tearDown(), shouldSkip()
 */

#ifndef TEST_FRAMEWORK_HPP
#define TEST_FRAMEWORK_HPP

#include <string>
#include <string_view>
#include <vector>
#include <memory>

namespace TestFramework {

/**
 * Test result enumeration.
 */
enum class TestResult {
    Passed,
    Failed,
    Skipped,
    Error
};

/**
 * Converts TestResult to string for display.
 */
[[nodiscard]] constexpr std::string_view resultToString(TestResult result);

/**
 * Abstract base class for test cases.
 *
 * The template method `run()` ensures all tests follow the same lifecycle:
 * setup -> execute -> verify -> teardown
 *
 * This pattern is used by testing frameworks like Google Test, JUnit, etc.
 */
class TestCase {
public:
    explicit TestCase(std::string name);
    virtual ~TestCase() = default;

    /**
     * TEMPLATE METHOD
     * ---------------
     * Defines the test execution lifecycle. This ensures consistent
     * behavior across all test types: proper setup and cleanup.
     */
    TestResult run();

    [[nodiscard]] const std::string& getName() const { return testName_; }

protected:
    // -------------------------------------------------------------------------
    // PRIMITIVE OPERATIONS
    // -------------------------------------------------------------------------

    /**
     * Execute the actual test logic.
     * This is where the test exercises the system under test.
     */
    virtual void runTest() = 0;

    /**
     * Verify that the test results are correct.
     * Returns true if all assertions pass.
     */
    [[nodiscard]] virtual bool verify() = 0;

    // -------------------------------------------------------------------------
    // HOOK METHODS
    // -------------------------------------------------------------------------

    /**
     * Set up test fixtures and environment.
     * Override to prepare databases, mock objects, etc.
     */
    virtual void setUp();

    /**
     * Clean up after the test.
     * Override to release resources, reset state, etc.
     */
    virtual void tearDown();

    /**
     * Determine if this test should be skipped.
     * Override to add conditional test execution.
     */
    [[nodiscard]] virtual bool shouldSkip() const;

    std::string testName_;
};

/**
 * Unit test example - testing a simple calculator.
 */
class CalculatorUnitTest : public TestCase {
public:
    CalculatorUnitTest();

protected:
    void setUp() override;
    void runTest() override;
    [[nodiscard]] bool verify() override;

private:
    [[nodiscard]] static int add(int a, int b) { return a + b; }
    int result_{0};
};

/**
 * Integration test example - testing database connection.
 */
class DatabaseIntegrationTest : public TestCase {
public:
    DatabaseIntegrationTest();

protected:
    void setUp() override;
    void runTest() override;
    [[nodiscard]] bool verify() override;
    void tearDown() override;

private:
    bool isConnected_{false};
    int rowsFound_{0};
};

/**
 * End-to-end test example - testing a web API.
 */
class ApiEndToEndTest : public TestCase {
public:
    ApiEndToEndTest();

protected:
    void setUp() override;
    void runTest() override;
    [[nodiscard]] bool verify() override;
    void tearDown() override;
    [[nodiscard]] bool shouldSkip() const override;

private:
    bool serverRunning_{false};
    int statusCode_{0};
    bool skipE2ETests_{false};
};

/**
 * Test suite runner that executes multiple tests.
 */
class TestSuite {
public:
    void addTest(std::unique_ptr<TestCase> test);
    void runAll();

private:
    std::vector<std::unique_ptr<TestCase>> tests_;
};

/**
 * Demonstration function that shows the pattern in action.
 */
void demonstrate();

} // namespace TestFramework

#endif // TEST_FRAMEWORK_HPP
