/**
 * Template Method Pattern - Example 3: Build System / Compilation Pipeline
 * Implementation file
 */

#include "build_system.hpp"
#include "compat.hpp"
#include <iostream>

namespace BuildSystem {

// =============================================================================
// BuildPipeline Base Class Implementation
// =============================================================================

BuildPipeline::BuildPipeline(std::string projectName)
    : projectName_(std::move(projectName)) {}

bool BuildPipeline::build(std::span<const std::string> sourceFiles) {
    std::cout << compat::format("\n>>> Building project: {} <<<\n", projectName_);

    // Step 1: Validate the project configuration
    if (!validate()) {
        std::cout << "  [ERROR] Validation failed!\n";
        return false;
    }

    // Step 2: Pre-compilation hook (optional)
    preCompile();

    // Step 3: Compile source files (abstract)
    auto objectFiles = compile(sourceFiles);
    if (objectFiles.empty()) {
        std::cout << "  [ERROR] Compilation failed!\n";
        return false;
    }

    // Step 4: Link object files (abstract)
    if (!link(objectFiles)) {
        std::cout << "  [ERROR] Linking failed!\n";
        return false;
    }

    // Step 5: Post-link hook (optional)
    postLink();

    // Step 6: Package the output (abstract)
    if (!package()) {
        std::cout << "  [ERROR] Packaging failed!\n";
        return false;
    }

    // Step 7: Run tests if enabled
    if (shouldRunTests()) {
        runTests();
    }

    std::cout << compat::format(">>> Build complete for {} <<<\n", projectName_);
    return true;
}

void BuildPipeline::preCompile() {
    // Default: nothing
}

void BuildPipeline::postLink() {
    // Default: nothing
}

bool BuildPipeline::shouldRunTests() const {
    return true;  // Default: run tests
}

void BuildPipeline::runTests() {
    std::cout << "  [Base] Running default test suite...\n";
}

bool BuildPipeline::validate() const {
    std::cout << "  [Base] Validating project configuration...\n";
    return !projectName_.empty();
}

// =============================================================================
// CppBuildPipeline Implementation
// =============================================================================

CppBuildPipeline::CppBuildPipeline(const std::string& projectName)
    : BuildPipeline(projectName) {}

std::vector<std::string> CppBuildPipeline::compile(std::span<const std::string> sources) {
    std::cout << "  [C++] Compiling with g++ -std=c++20...\n";
    std::vector<std::string> objects;
    for (const auto& src : sources) {
        std::string obj = src.substr(0, src.rfind('.')) + ".o";
        std::cout << compat::format("    Compiling {} -> {}\n", src, obj);
        objects.push_back(obj);
    }
    return objects;
}

bool CppBuildPipeline::link(const std::vector<std::string>& objectFiles) {
    std::cout << compat::format("  [C++] Linking {} object files...\n", objectFiles.size());
    std::cout << "    g++ -o output.exe ";
    for (const auto& obj : objectFiles) {
        std::cout << obj << " ";
    }
    std::cout << "\n";
    return true;
}

bool CppBuildPipeline::package() {
    std::cout << "  [C++] Creating distribution package...\n";
    std::cout << "    Stripping debug symbols\n";
    std::cout << "    Copying shared libraries\n";
    std::cout << "    Creating tarball\n";
    return true;
}

void CppBuildPipeline::preCompile() {
    std::cout << "  [C++] Pre-compile: Running CMake configuration...\n";
}

void CppBuildPipeline::postLink() {
    std::cout << "  [C++] Post-link: Generating debug symbols file...\n";
}

// =============================================================================
// JavaBuildPipeline Implementation
// =============================================================================

JavaBuildPipeline::JavaBuildPipeline(const std::string& projectName)
    : BuildPipeline(projectName) {}

std::vector<std::string> JavaBuildPipeline::compile(std::span<const std::string> sources) {
    std::cout << "  [Java] Compiling with javac...\n";
    std::vector<std::string> classFiles;
    for (const auto& src : sources) {
        std::string cls = src.substr(0, src.rfind('.')) + ".class";
        std::cout << compat::format("    javac {} -> {}\n", src, cls);
        classFiles.push_back(cls);
    }
    return classFiles;
}

bool JavaBuildPipeline::link(const std::vector<std::string>& objectFiles) {
    std::cout << compat::format("  [Java] Organizing {} class files...\n", objectFiles.size());
    std::cout << "    (Java doesn't require traditional linking)\n";
    return true;
}

bool JavaBuildPipeline::package() {
    std::cout << "  [Java] Creating JAR package...\n";
    std::cout << "    jar -cvf output.jar *.class\n";
    std::cout << "    Adding MANIFEST.MF\n";
    return true;
}

void JavaBuildPipeline::preCompile() {
    std::cout << "  [Java] Pre-compile: Processing annotations...\n";
}

void JavaBuildPipeline::runTests() {
    std::cout << "  [Java] Running JUnit test suite...\n";
    std::cout << "    mvn test\n";
}

// =============================================================================
// PythonBuildPipeline Implementation
// =============================================================================

PythonBuildPipeline::PythonBuildPipeline(const std::string& projectName)
    : BuildPipeline(projectName) {}

std::vector<std::string> PythonBuildPipeline::compile(std::span<const std::string> sources) {
    std::cout << "  [Python] Generating bytecode with py_compile...\n";
    std::vector<std::string> pycFiles;
    for (const auto& src : sources) {
        std::string pyc = src + "c";  // .py -> .pyc
        std::cout << compat::format("    python -m py_compile {} -> {}\n", src, pyc);
        pycFiles.push_back(pyc);
    }
    return pycFiles;
}

bool PythonBuildPipeline::link(const std::vector<std::string>& /*objectFiles*/) {
    std::cout << "  [Python] No linking required for Python.\n";
    return true;
}

bool PythonBuildPipeline::package() {
    std::cout << "  [Python] Creating wheel package...\n";
    std::cout << "    python -m build\n";
    std::cout << "    Creating dist/*.whl\n";
    return true;
}

void PythonBuildPipeline::preCompile() {
    std::cout << "  [Python] Pre-compile: Checking syntax with flake8...\n";
}

bool PythonBuildPipeline::shouldRunTests() const {
    return false;  // Quick build mode
}

// =============================================================================
// Demonstration
// =============================================================================

void demonstrate() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "EXAMPLE 3: Build System / Compilation Pipeline\n";
    std::cout << std::string(70, '=') << "\n";

    // C++ project sources
    std::vector<std::string> cppSources = {"main.cpp", "utils.cpp", "config.cpp"};
    auto cppPipeline = std::make_unique<CppBuildPipeline>("MyApp");
    cppPipeline->build(cppSources);

    // Java project sources
    std::vector<std::string> javaSources = {"Main.java", "Service.java"};
    auto javaPipeline = std::make_unique<JavaBuildPipeline>("MyService");
    javaPipeline->build(javaSources);

    // Python project sources
    std::vector<std::string> pythonSources = {"app.py", "utils.py"};
    auto pythonPipeline = std::make_unique<PythonBuildPipeline>("MyScript");
    pythonPipeline->build(pythonSources);
}

} // namespace BuildSystem
