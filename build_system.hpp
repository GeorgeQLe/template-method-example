/**
 * Template Method Pattern (GoF) - Example 3: Build System / Compilation Pipeline
 * ===============================================================================
 *
 * WHY TEMPLATE METHOD (not Strategy)?
 * ------------------------------------
 * This example demonstrates a FIXED BUILD PIPELINE: validate -> compile -> link -> package
 *
 * Template Method is the right choice here because:
 * 1. The BUILD PHASES have dependencies - can't link before compiling
 * 2. Steps share PROJECT STATE - project name, output paths, configuration
 * 3. The base class ENFORCES validation and provides error handling
 * 4. Hook methods (preCompile, postLink) allow customization at specific points
 * 5. Test execution is controlled by the base class (shouldRunTests hook)
 *
 * Why NOT Strategy Pattern here?
 * - Build phases are interdependent (link needs compile output)
 * - Can't swap linker independently of compiler (they must be compatible)
 * - Project state (name, paths) must flow through all phases
 * - Error handling and flow control are managed centrally
 *
 * CONTRAST: Strategy WOULD be better for:
 * - Optimization levels (O0, O1, O2, O3) - independent, swappable settings
 * - Code formatters (clang-format vs prettier) - independent tools
 * - Package registries (npm vs yarn) - interchangeable implementations
 * Because those are ISOLATED decisions that don't affect the overall structure.
 *
 * GoF Classification:
 * - AbstractClass: BuildPipeline
 * - ConcreteClass: CppBuildPipeline, JavaBuildPipeline, PythonBuildPipeline
 * - Template Method: build()
 * - Primitive Operations: compile(), link(), package()
 * - Hook Operations: preCompile(), postLink(), shouldRunTests(), runTests()
 */

#ifndef BUILD_SYSTEM_HPP
#define BUILD_SYSTEM_HPP

#include <string>
#include <vector>
#include <memory>
#include <span>
#include <concepts>

namespace BuildSystem {

/**
 * C++20 Concept for source files that can be built.
 */
template<typename T>
concept Buildable = requires(T t) {
    { t.getSourceFiles() } -> std::convertible_to<std::vector<std::string>>;
    { t.getOutputPath() } -> std::convertible_to<std::string>;
};

/**
 * Abstract base class for language-specific build processes.
 *
 * The template method `build()` defines the standard build pipeline.
 * Each language implements the steps according to its toolchain.
 */
class BuildPipeline {
public:
    explicit BuildPipeline(std::string projectName);
    virtual ~BuildPipeline() = default;

    /**
     * TEMPLATE METHOD
     * ---------------
     * Defines the complete build process. While each language has different
     * compilation commands, they all follow this general structure.
     *
     * Uses C++20 std::span for viewing the source files.
     */
    bool build(std::span<const std::string> sourceFiles);

protected:
    // -------------------------------------------------------------------------
    // PRIMITIVE OPERATIONS
    // -------------------------------------------------------------------------

    /**
     * Compile source files into object files or intermediate representation.
     */
    [[nodiscard]] virtual std::vector<std::string>
    compile(std::span<const std::string> sources) = 0;

    /**
     * Link object files into an executable or library.
     */
    [[nodiscard]] virtual bool link(const std::vector<std::string>& objectFiles) = 0;

    /**
     * Package the build output (create JAR, bundle, installer, etc.)
     */
    [[nodiscard]] virtual bool package() = 0;

    // -------------------------------------------------------------------------
    // HOOK METHODS
    // -------------------------------------------------------------------------

    /**
     * Called before compilation. Can be used for code generation, preprocessing.
     */
    virtual void preCompile();

    /**
     * Called after linking. Can be used for stripping symbols, optimization.
     */
    virtual void postLink();

    /**
     * Determines whether tests should run after build.
     * Subclasses can override to disable tests.
     */
    [[nodiscard]] virtual bool shouldRunTests() const;

    /**
     * Run the test suite. Default implementation.
     */
    virtual void runTests();

    // -------------------------------------------------------------------------
    // CONCRETE METHODS
    // -------------------------------------------------------------------------

    /**
     * Validate project configuration. Shared implementation.
     */
    [[nodiscard]] bool validate() const;

    std::string projectName_;
    std::string outputPath_;
};

/**
 * C++ build pipeline implementation.
 * Uses compiler like g++ or clang++.
 */
class CppBuildPipeline : public BuildPipeline {
public:
    explicit CppBuildPipeline(const std::string& projectName);

protected:
    [[nodiscard]] std::vector<std::string>
    compile(std::span<const std::string> sources) override;

    [[nodiscard]] bool link(const std::vector<std::string>& objectFiles) override;
    [[nodiscard]] bool package() override;

    void preCompile() override;
    void postLink() override;
};

/**
 * Java build pipeline implementation.
 * Uses javac and jar tools.
 */
class JavaBuildPipeline : public BuildPipeline {
public:
    explicit JavaBuildPipeline(const std::string& projectName);

protected:
    [[nodiscard]] std::vector<std::string>
    compile(std::span<const std::string> sources) override;

    [[nodiscard]] bool link(const std::vector<std::string>& objectFiles) override;
    [[nodiscard]] bool package() override;

    void preCompile() override;
    void runTests() override;
};

/**
 * Python build pipeline implementation.
 * Python is interpreted, so "compilation" means bytecode generation.
 */
class PythonBuildPipeline : public BuildPipeline {
public:
    explicit PythonBuildPipeline(const std::string& projectName);

protected:
    [[nodiscard]] std::vector<std::string>
    compile(std::span<const std::string> sources) override;

    [[nodiscard]] bool link(const std::vector<std::string>& objectFiles) override;
    [[nodiscard]] bool package() override;

    void preCompile() override;

    // Python often skips tests in quick builds
    [[nodiscard]] bool shouldRunTests() const override;
};

/**
 * Demonstration function that shows the pattern in action.
 */
void demonstrate();

} // namespace BuildSystem

#endif // BUILD_SYSTEM_HPP
