/**
 * Template Method Design Pattern (Gang of Four) - Comprehensive Examples
 * =======================================================================
 *
 * PATTERN DEFINITION (GoF):
 * -------------------------
 * "Define the skeleton of an algorithm in an operation, deferring some steps
 * to subclasses. Template Method lets subclasses redefine certain steps of
 * an algorithm without changing the algorithm's structure."
 *
 * KEY STRUCTURAL ELEMENTS:
 * ------------------------
 * 1. AbstractClass: Defines the template method and declares abstract
 *    primitive operations that concrete subclasses must implement
 * 2. ConcreteClass: Implements the primitive operations to carry out
 *    subclass-specific steps of the algorithm
 * 3. Template Method: A concrete method in the base class that defines
 *    the algorithm's skeleton by calling primitive operations
 *
 * TEMPLATE METHOD vs STRATEGY PATTERN - WHEN TO USE WHICH:
 * =========================================================
 *
 * Use TEMPLATE METHOD when:
 * -------------------------
 * - You have a FIXED algorithm skeleton that must execute in a specific order
 * - Steps need ACCESS to shared state in the base class
 * - You want to ENFORCE invariant parts of the algorithm
 * - Variants only differ in SPECIFIC STEPS, not the entire algorithm
 * - You need HOOKS for optional extension points
 * - The relationship is "is-a" (inheritance makes semantic sense)
 *
 * Use STRATEGY PATTERN when:
 * --------------------------
 * - You need to SWAP algorithms at RUNTIME
 * - Algorithms are COMPLETELY independent and interchangeable
 * - You want to AVOID deep inheritance hierarchies
 * - The algorithm doesn't need the context's internal state
 * - You have MANY algorithm variants (would cause class explosion with inheritance)
 * - The relationship is "has-a" (composition over inheritance)
 *
 * COMPARISON TABLE:
 * -----------------
 * | Aspect              | Template Method      | Strategy            |
 * |---------------------|----------------------|---------------------|
 * | Mechanism           | Inheritance          | Composition         |
 * | Binding time        | Compile-time         | Runtime             |
 * | Algorithm control   | Base class           | Client/Context      |
 * | Replaces            | Steps of algorithm   | Entire algorithm    |
 * | State access        | Has parent's state   | Receives params     |
 * | Flexibility         | Less (fixed skeleton)| More (swappable)    |
 * | Class count         | One per variant      | One per strategy    |
 *
 * EXAMPLES IN THIS PROJECT:
 * -------------------------
 * Each example is designed to show when Template Method is the RIGHT choice:
 *
 * 1. Data Mining: Fixed pipeline (open->extract->parse->analyze->close)
 *    - Steps need base class file handle state
 *    - Order is critical and invariant
 *    - Why not Strategy? Steps aren't independently swappable
 *
 * 2. Game AI: Fixed turn loop (perceive->decide->act->recover)
 *    - Steps need character state (health, mana, position)
 *    - Turn structure is enforced by game rules
 *    - Why not Strategy? Turn phases must happen in order
 *
 * 3. Build System: Fixed pipeline (validate->compile->link->package)
 *    - Steps share project configuration state
 *    - Build phases have dependencies on each other
 *    - Why not Strategy? Can't swap link independently of compile
 *
 * 4. Test Framework: Fixed lifecycle (setup->test->verify->teardown)
 *    - Teardown MUST run even if test fails (guaranteed cleanup)
 *    - Framework enforces proper resource management
 *    - Why not Strategy? Lifecycle order is non-negotiable
 *
 * 5. Network Protocol: Fixed request handling pipeline
 *    - Error handling is standardized across protocols
 *    - Authentication/rate limiting are hook points
 *    - Why not Strategy? Protocol handlers share significant logic
 *
 * 6. CRTP Sort: Compile-time Template Method variant
 *    - Shows high-performance alternative using static polymorphism
 *    - Same pattern, different implementation mechanism
 *
 * C++20 FEATURES USED:
 * --------------------
 * - Concepts and constraints
 * - std::format
 * - [[nodiscard]] attribute
 * - std::span
 * - Three-way comparison operator (<=>)
 * - constexpr improvements
 */

#include <iostream>

// Include all example headers
#include "data_mining.hpp"
#include "game_ai.hpp"
#include "build_system.hpp"
#include "test_framework.hpp"
#include "network_protocol.hpp"
#include "modern_crtp.hpp"

int main() {
    std::cout << R"(
╔═══════════════════════════════════════════════════════════════════════════╗
║       TEMPLATE METHOD DESIGN PATTERN (GoF) - C++20 EXAMPLES               ║
╠═══════════════════════════════════════════════════════════════════════════╣
║  "Define the skeleton of an algorithm in an operation, deferring some     ║
║   steps to subclasses. Template Method lets subclasses redefine certain   ║
║   steps of an algorithm without changing the algorithm's structure."      ║
║                                              - Gang of Four, 1994         ║
╠═══════════════════════════════════════════════════════════════════════════╣
║  KEY DIFFERENCE FROM STRATEGY PATTERN:                                    ║
║  • Template Method: Inheritance-based, fixed skeleton, varies STEPS       ║
║  • Strategy: Composition-based, swappable at runtime, varies ALGORITHM    ║
╚═══════════════════════════════════════════════════════════════════════════╝
)";

    // Run all demonstrations
    DataMining::demonstrate();
    GameAI::demonstrate();
    BuildSystem::demonstrate();
    TestFramework::demonstrate();
    NetworkProtocol::demonstrate();
    ModernCRTP::demonstrate();

    std::cout << R"(

╔═══════════════════════════════════════════════════════════════════════════╗
║                          KEY TAKEAWAYS (GoF)                              ║
╠═══════════════════════════════════════════════════════════════════════════╣
║  1. Template Method = Algorithm SKELETON in base + STEPS in subclasses    ║
║  2. Primitive Operations: Abstract methods subclasses MUST implement      ║
║  3. Hook Operations: Virtual methods with default impl (OPTIONAL override)║
║  4. Hollywood Principle: "Don't call us, we'll call you"                  ║
║  5. Inversion of Control: Base class controls flow, calls derived methods ║
╠═══════════════════════════════════════════════════════════════════════════╣
║                     WHEN TO PREFER TEMPLATE METHOD                        ║
╠═══════════════════════════════════════════════════════════════════════════╣
║  ✓ Fixed algorithm structure that MUST be enforced                        ║
║  ✓ Steps need access to shared state in base class                        ║
║  ✓ Variants differ only in SPECIFIC STEPS, not entire algorithm           ║
║  ✓ You need guaranteed setup/teardown (resource management)               ║
║  ✓ "is-a" relationship makes semantic sense                               ║
╠═══════════════════════════════════════════════════════════════════════════╣
║                       WHEN TO PREFER STRATEGY                             ║
╠═══════════════════════════════════════════════════════════════════════════╣
║  ✓ Need to swap ENTIRE algorithms at RUNTIME                              ║
║  ✓ Algorithms are completely independent (no shared skeleton)             ║
║  ✓ Want to avoid inheritance hierarchies                                  ║
║  ✓ Many algorithm variants (would cause class explosion)                  ║
║  ✓ "has-a" relationship (context HAS a strategy)                          ║
╚═══════════════════════════════════════════════════════════════════════════╝
)";

    return 0;
}
