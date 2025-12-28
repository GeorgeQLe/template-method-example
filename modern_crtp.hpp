/**
 * Template Method Pattern (GoF) - Example 6: Modern C++20 with CRTP
 * ===================================================================
 *
 * This is a COMPILE-TIME variant of Template Method using CRTP
 * (Curiously Recurring Template Pattern).
 *
 * WHY TEMPLATE METHOD (not Strategy)?
 * ------------------------------------
 * This example demonstrates a FIXED SORT WORKFLOW: preSort -> doSort -> postSort -> verify
 *
 * Template Method is the right choice here because:
 * 1. SORTING WORKFLOW is invariant - preprocess, sort, postprocess, verify
 * 2. The base class GUARANTEES verification happens after sorting
 * 3. Sorting algorithms share common infrastructure (verification, hooks)
 * 4. Each algorithm is a COMPLETE VARIANT, not a composable piece
 *
 * Why NOT Strategy Pattern here?
 * - Sort algorithms aren't typically swapped at runtime
 * - We want compile-time optimization (inlining, devirtualization)
 * - The workflow is fixed, only the sort step varies significantly
 *
 * CONTRAST: Strategy WOULD be better for:
 * - When you need RUNTIME algorithm selection based on data size/type
 * - When algorithms are truly independent (no shared pre/post processing)
 * - When you need to inject algorithms from external configuration
 *
 * CRTP vs Virtual Template Method:
 * ---------------------------------
 * | Aspect              | Virtual (runtime) | CRTP (compile-time)  |
 * |---------------------|-------------------|----------------------|
 * | Polymorphism        | Runtime           | Compile-time         |
 * | Performance         | Virtual call cost | Fully inlinable      |
 * | Flexibility         | Dynamic dispatch  | Static dispatch      |
 * | Type heterogeneity  | Yes (containers)  | No (each type unique)|
 * | Code size           | Shared vtable     | Code duplication     |
 *
 * Use CRTP when:
 * - Performance is critical (hot paths, tight loops)
 * - Types are known at compile time
 * - You want the optimizer to inline everything
 *
 * GoF Classification:
 * - AbstractClass: SortAlgorithm<Derived> (CRTP base)
 * - ConcreteClass: QuickSort, MergeSort, HeapSort
 * - Template Method: sort() - defined in CRTP base
 * - Primitive Operations: doSort() - must be implemented by derived
 * - Hook Operations: preSort(), postSort() - optional override
 */

#ifndef MODERN_CRTP_HPP
#define MODERN_CRTP_HPP

#include <vector>
#include <string>
#include <string_view>
#include <algorithm>

namespace ModernCRTP {

/**
 * CRTP base class for compile-time Template Method pattern.
 *
 * Instead of virtual functions, this uses static polymorphism.
 * The derived class is passed as a template parameter, allowing
 * the base class to call derived methods without virtual dispatch.
 *
 * Benefits:
 * - No virtual table overhead
 * - Inlining opportunities for the compiler
 * - Compile-time type checking
 *
 * Trade-offs:
 * - Cannot store different types in a container without type erasure
 * - All types must be known at compile time
 */
template<typename Derived>
class SortAlgorithm {
public:
    /**
     * TEMPLATE METHOD (CRTP version)
     * --------------------------------
     * Uses static_cast to call the derived class methods.
     * This is resolved at compile time, not runtime.
     */
    template<typename T>
    void sort(std::vector<T>& data);

protected:
    // Default implementations for hooks
    template<typename T>
    void preSort([[maybe_unused]] std::vector<T>& data) {
        // Default: nothing
    }

    template<typename T>
    void postSort([[maybe_unused]] std::vector<T>& data) {
        // Default: nothing
    }

    // Concrete helper method
    template<typename T>
    [[nodiscard]] bool verifySorted(const std::vector<T>& data) const {
        return std::is_sorted(data.begin(), data.end());
    }

private:
    // CRTP helper to get derived class reference
    [[nodiscard]] Derived& derived() {
        return static_cast<Derived&>(*this);
    }
    [[nodiscard]] const Derived& derived() const {
        return static_cast<const Derived&>(*this);
    }
};

/**
 * Quick Sort implementation using CRTP.
 */
class QuickSort : public SortAlgorithm<QuickSort> {
public:
    [[nodiscard]] static constexpr std::string_view name() { return "QuickSort"; }

    template<typename T>
    void doSort(std::vector<T>& data) {
        std::sort(data.begin(), data.end());
    }

    template<typename T>
    void preSort(std::vector<T>& data);
};

/**
 * Merge Sort implementation using CRTP.
 */
class MergeSort : public SortAlgorithm<MergeSort> {
public:
    [[nodiscard]] static constexpr std::string_view name() { return "MergeSort"; }

    template<typename T>
    void doSort(std::vector<T>& data) {
        std::stable_sort(data.begin(), data.end());
    }

    template<typename T>
    void postSort(std::vector<T>& data);
};

/**
 * Heap Sort implementation using CRTP.
 */
class HeapSort : public SortAlgorithm<HeapSort> {
public:
    [[nodiscard]] static constexpr std::string_view name() { return "HeapSort"; }

    template<typename T>
    void doSort(std::vector<T>& data) {
        std::make_heap(data.begin(), data.end());
        std::sort_heap(data.begin(), data.end());
    }

    template<typename T>
    void preSort(std::vector<T>& data);
};

/**
 * Demonstration function that shows the pattern in action.
 */
void demonstrate();

} // namespace ModernCRTP

// Include the template implementation
#include "modern_crtp.tpp"

#endif // MODERN_CRTP_HPP
