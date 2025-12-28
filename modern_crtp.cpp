/**
 * Template Method Pattern - Example 6: Modern C++20 with CRTP
 * Implementation file (non-template parts)
 */

#include "modern_crtp.hpp"
#include "compat.hpp"
#include <iostream>

namespace ModernCRTP {

// =============================================================================
// Demonstration
// =============================================================================

void demonstrate() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "EXAMPLE 6: Modern C++20 Template Method with CRTP\n";
    std::cout << std::string(70, '=') << "\n";

    std::vector<int> data1 = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    std::vector<int> data2 = data1;
    std::vector<int> data3 = data1;

    // Each sort algorithm follows the same template but with different implementations
    QuickSort quickSort;
    quickSort.sort(data1);

    MergeSort mergeSort;
    mergeSort.sort(data2);

    HeapSort heapSort;
    heapSort.sort(data3);

    // Print results
    std::cout << "\nSorted results:\n";
    auto printVec = [](const std::vector<int>& v, const char* name) {
        std::cout << compat::format("  {}: ", name);
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    };

    printVec(data1, "QuickSort");
    printVec(data2, "MergeSort");
    printVec(data3, "HeapSort");
}

} // namespace ModernCRTP
