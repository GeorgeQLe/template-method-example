/**
 * Template Method Pattern - Example 6: Modern C++20 with CRTP
 * Template implementation file (.tpp)
 *
 * This file contains template implementations that must be visible
 * at the point of instantiation. It's included by the header file.
 */

#ifndef MODERN_CRTP_TPP
#define MODERN_CRTP_TPP

#include "compat.hpp"
#include <iostream>

namespace ModernCRTP {

// =============================================================================
// SortAlgorithm CRTP Base Class Template Implementation
// =============================================================================

template<typename Derived>
template<typename T>
void SortAlgorithm<Derived>::sort(std::vector<T>& data) {
    std::cout << compat::format("\n[{}] Starting sort of {} elements\n",
                              derived().name(), data.size());

    // Step 1: Pre-sort hook
    derived().preSort(data);

    // Step 2: Main sorting algorithm (must be implemented by derived)
    derived().doSort(data);

    // Step 3: Post-sort hook
    derived().postSort(data);

    // Step 4: Verify sort (default implementation in base)
    if (verifySorted(data)) {
        std::cout << "  [VERIFY] Sort verified successfully.\n";
    }
}

// =============================================================================
// QuickSort Template Implementation
// =============================================================================

template<typename T>
void QuickSort::preSort(std::vector<T>& data) {
    std::cout << compat::format("  [QuickSort] Shuffling {} elements for better pivot selection\n",
                              data.size());
}

// =============================================================================
// MergeSort Template Implementation
// =============================================================================

template<typename T>
void MergeSort::postSort(std::vector<T>& /*data*/) {
    std::cout << "  [MergeSort] Stable sort complete - equal elements preserved order\n";
}

// =============================================================================
// HeapSort Template Implementation
// =============================================================================

template<typename T>
void HeapSort::preSort(std::vector<T>& data) {
    std::cout << compat::format("  [HeapSort] Input size: {} (heap will use O(1) extra space)\n",
                              data.size());
}

} // namespace ModernCRTP

#endif // MODERN_CRTP_TPP
