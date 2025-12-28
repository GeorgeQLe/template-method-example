/**
 * Template Method Pattern - Example 1: Data Mining / Document Processing
 * Implementation file
 */

#include "data_mining.hpp"
#include "compat.hpp"
#include <iostream>
#include <sstream>

namespace DataMining {

// =============================================================================
// DataMiner Base Class Implementation
// =============================================================================

void DataMiner::mine(const std::string& path) {
    std::cout << compat::format("\n=== Starting data mining for: {} ===\n", path);

    // Step 1: Open the data source
    openFile(path);

    // Step 2: Extract raw data (abstract - must be implemented by subclasses)
    std::string rawData = extractData();

    // Step 3: Parse the raw data into structured format (abstract)
    auto parsedData = parseData(rawData);

    // Step 4: Analyze the data (abstract)
    auto analysis = analyzeData(parsedData);

    // Step 5: Hook method - optional post-processing
    // Subclasses can override this, but don't have to
    postProcess(analysis);

    // Step 6: Generate report (concrete method with default implementation)
    generateReport(analysis);

    // Step 7: Cleanup
    closeFile();

    std::cout << "=== Mining complete ===\n";
}

void DataMiner::postProcess([[maybe_unused]] const std::string& analysis) {
    // Default: do nothing
    // This is a "hook" - subclasses may override if needed
}

void DataMiner::openFile(const std::string& path) {
    filePath_ = path;
    std::cout << compat::format("  [Base] Opening file: {}\n", path);
}

void DataMiner::generateReport(const std::string& analysis) {
    std::cout << compat::format("  [Base] Report:\n{}\n", analysis);
}

void DataMiner::closeFile() {
    std::cout << compat::format("  [Base] Closing file: {}\n", filePath_);
    filePath_.clear();
}

// =============================================================================
// CsvDataMiner Implementation
// =============================================================================

std::string CsvDataMiner::extractData() {
    std::cout << "  [CSV] Extracting comma-separated values...\n";
    // Simulated CSV data
    return "name,age,city\nAlice,30,NYC\nBob,25,LA\nCharlie,35,Chicago";
}

std::vector<std::string> CsvDataMiner::parseData(const std::string& rawData) {
    std::cout << "  [CSV] Parsing CSV rows and columns...\n";
    std::vector<std::string> rows;
    std::istringstream stream(rawData);
    std::string line;
    while (std::getline(stream, line)) {
        rows.push_back(line);
    }
    return rows;
}

std::string CsvDataMiner::analyzeData(const std::vector<std::string>& data) {
    std::cout << "  [CSV] Analyzing tabular data...\n";
    return compat::format("    CSV Analysis: {} rows found, including header", data.size());
}

// =============================================================================
// JsonDataMiner Implementation
// =============================================================================

std::string JsonDataMiner::extractData() {
    std::cout << "  [JSON] Extracting JSON content...\n";
    return R"({"users": [{"name": "Alice"}, {"name": "Bob"}]})";
}

std::vector<std::string> JsonDataMiner::parseData(const std::string& /*rawData*/) {
    std::cout << "  [JSON] Parsing JSON structure...\n";
    // Simplified parsing - in real code, use a JSON library
    return {"user: Alice", "user: Bob"};
}

std::string JsonDataMiner::analyzeData(const std::vector<std::string>& data) {
    std::cout << "  [JSON] Analyzing JSON objects...\n";
    return compat::format("    JSON Analysis: {} user objects found", data.size());
}

void JsonDataMiner::postProcess(const std::string& /*analysis*/) {
    std::cout << "  [JSON] Post-processing: Validating JSON schema...\n";
}

// =============================================================================
// PdfDataMiner Implementation
// =============================================================================

std::string PdfDataMiner::extractData() {
    std::cout << "  [PDF] Extracting text from PDF pages using OCR...\n";
    // PDF extraction is typically more complex
    return "Page 1: Introduction\nPage 2: Data Analysis\nPage 3: Conclusion";
}

std::vector<std::string> PdfDataMiner::parseData(const std::string& rawData) {
    std::cout << "  [PDF] Parsing PDF page content...\n";
    std::vector<std::string> pages;
    std::istringstream stream(rawData);
    std::string line;
    while (std::getline(stream, line)) {
        pages.push_back(line);
    }
    return pages;
}

std::string PdfDataMiner::analyzeData(const std::vector<std::string>& data) {
    std::cout << "  [PDF] Analyzing document structure...\n";
    return compat::format("    PDF Analysis: {} pages extracted", data.size());
}

void PdfDataMiner::generateReport(const std::string& analysis) {
    std::cout << "  [PDF] Generating paginated report:\n";
    std::cout << compat::format("    {}\n", analysis);
    std::cout << "    (PDF reports include page references)\n";
}

// =============================================================================
// Demonstration
// =============================================================================

void demonstrate() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "EXAMPLE 1: Data Mining / Document Processing\n";
    std::cout << std::string(70, '=') << "\n";

    // Using polymorphism - same interface, different implementations
    std::vector<std::unique_ptr<DataMiner>> miners;
    miners.push_back(std::make_unique<CsvDataMiner>());
    miners.push_back(std::make_unique<JsonDataMiner>());
    miners.push_back(std::make_unique<PdfDataMiner>());

    std::vector<std::string> files = {"data.csv", "config.json", "report.pdf"};

    for (size_t i = 0; i < miners.size(); ++i) {
        miners[i]->mine(files[i]);
    }
}

} // namespace DataMining
