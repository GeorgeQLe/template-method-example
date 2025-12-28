/**
 * Template Method Pattern (GoF) - Example 1: Data Mining / Document Processing
 * =============================================================================
 *
 * WHY TEMPLATE METHOD (not Strategy)?
 * ------------------------------------
 * This example demonstrates a FIXED PIPELINE: open -> extract -> parse -> analyze -> close
 *
 * Template Method is the right choice here because:
 * 1. The ALGORITHM STRUCTURE is invariant - every document MUST be opened before
 *    extraction, parsed before analysis, and closed after processing
 * 2. Steps need ACCESS TO SHARED STATE - the file handle (filePath_) is managed
 *    by the base class and shared across all steps
 * 3. The base class ENFORCES proper resource management (open/close)
 * 4. Subclasses only vary in HOW they extract/parse/analyze, not WHEN
 *
 * Why NOT Strategy Pattern here?
 * - Steps are not independently swappable (can't use CSV parser with PDF extractor)
 * - The pipeline order is non-negotiable
 * - Steps need the base class's file state
 * - Using Strategy would require passing file state between independent strategies
 *
 * GoF Classification:
 * - AbstractClass: DataMiner
 * - ConcreteClass: CsvDataMiner, JsonDataMiner, PdfDataMiner
 * - Template Method: mine()
 * - Primitive Operations: extractData(), parseData(), analyzeData()
 * - Hook Operations: postProcess(), generateReport()
 */

#ifndef DATA_MINING_HPP
#define DATA_MINING_HPP

#include <string>
#include <vector>
#include <memory>

namespace DataMining {

/**
 * Abstract base class that defines the template method for data mining.
 *
 * The template method `mine()` orchestrates the entire data mining process.
 * Subclasses must implement the abstract methods to handle specific file formats.
 */
class DataMiner {
public:
    virtual ~DataMiner() = default;

    /**
     * TEMPLATE METHOD
     * ---------------
     * This is the heart of the pattern. It defines the algorithm's skeleton
     * and calls primitive operations that subclasses will implement.
     *
     * Note: This method is NOT virtual - the algorithm structure is fixed.
     * This is a key principle: "Don't call us, we'll call you" (Hollywood Principle)
     */
    void mine(const std::string& path);

protected:
    // -------------------------------------------------------------------------
    // PRIMITIVE OPERATIONS (Abstract Methods)
    // -------------------------------------------------------------------------
    // These MUST be overridden by subclasses. They represent the varying
    // parts of the algorithm that depend on the specific file format.

    /**
     * Extract raw data from the opened file.
     * Each file format requires different extraction logic.
     */
    [[nodiscard]] virtual std::string extractData() = 0;

    /**
     * Parse raw string data into a structured vector format.
     * The parsing logic differs significantly between formats.
     */
    [[nodiscard]] virtual std::vector<std::string> parseData(const std::string& rawData) = 0;

    /**
     * Analyze the parsed data and return insights.
     * Different formats might support different analysis types.
     */
    [[nodiscard]] virtual std::string analyzeData(const std::vector<std::string>& data) = 0;

    // -------------------------------------------------------------------------
    // HOOK METHODS
    // -------------------------------------------------------------------------
    // These have default implementations (often empty) that subclasses CAN override.
    // They provide optional extension points in the algorithm.

    /**
     * Hook for post-processing. Default does nothing.
     * Subclasses can override to add format-specific post-processing.
     */
    virtual void postProcess([[maybe_unused]] const std::string& analysis);

    // -------------------------------------------------------------------------
    // CONCRETE METHODS
    // -------------------------------------------------------------------------
    // These have implementations that are shared across all subclasses.
    // They represent the invariant parts of the algorithm.

    /**
     * Opens the file at the given path.
     * This implementation is shared by all subclasses.
     */
    void openFile(const std::string& path);

    /**
     * Generates a report from the analysis.
     * Provides default implementation that subclasses can use or override.
     */
    virtual void generateReport(const std::string& analysis);

    /**
     * Closes the file and releases resources.
     */
    void closeFile();

    std::string filePath_;
};

/**
 * Concrete implementation for mining CSV files.
 * Implements all abstract methods with CSV-specific logic.
 */
class CsvDataMiner : public DataMiner {
protected:
    [[nodiscard]] std::string extractData() override;
    [[nodiscard]] std::vector<std::string> parseData(const std::string& rawData) override;
    [[nodiscard]] std::string analyzeData(const std::vector<std::string>& data) override;
};

/**
 * Concrete implementation for mining JSON files.
 * Demonstrates how the same algorithm works with different data formats.
 */
class JsonDataMiner : public DataMiner {
protected:
    [[nodiscard]] std::string extractData() override;
    [[nodiscard]] std::vector<std::string> parseData(const std::string& rawData) override;
    [[nodiscard]] std::string analyzeData(const std::vector<std::string>& data) override;

    // Override the hook method to add JSON-specific post-processing
    void postProcess(const std::string& analysis) override;
};

/**
 * Concrete implementation for mining PDF files.
 * Shows how complex formats might require more elaborate implementations.
 */
class PdfDataMiner : public DataMiner {
protected:
    [[nodiscard]] std::string extractData() override;
    [[nodiscard]] std::vector<std::string> parseData(const std::string& rawData) override;
    [[nodiscard]] std::string analyzeData(const std::vector<std::string>& data) override;

    // PDF has its own report generation with page numbers
    void generateReport(const std::string& analysis) override;
};

/**
 * Demonstration function that shows the pattern in action.
 */
void demonstrate();

} // namespace DataMining

#endif // DATA_MINING_HPP
