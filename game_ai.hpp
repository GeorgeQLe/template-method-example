/**
 * Template Method Pattern (GoF) - Example 2: Game AI Framework
 * =============================================================
 *
 * WHY TEMPLATE METHOD (not Strategy)?
 * ------------------------------------
 * This example demonstrates a FIXED TURN LOOP: perceive -> decide -> act -> recover
 *
 * Template Method is the right choice here because:
 * 1. The TURN STRUCTURE is enforced by game rules - perception MUST happen
 *    before decision, which MUST happen before action
 * 2. Steps need ACCESS TO CHARACTER STATE - health, mana, position are
 *    base class members that all steps can read/modify
 * 3. The onTurnEnd() hook provides consistent recovery phase handling
 * 4. Each character TYPE has consistent behavior (a Warrior always fights aggressively)
 *
 * Why NOT Strategy Pattern here?
 * - Can't mix-and-match (Warrior perception + Mage decision makes no sense)
 * - Turn phases have strict ordering requirements
 * - Character state (mana, health) must persist across phases
 * - Character identity is fixed at creation, not swapped at runtime
 *
 * CONTRAST: Strategy WOULD be better for:
 * - Swappable pathfinding algorithms (A*, Dijkstra, BFS)
 * - Interchangeable damage calculation formulas
 * - Runtime-configurable difficulty behaviors
 * Because those are INDEPENDENT algorithms that can be swapped without
 * affecting other systems.
 *
 * GoF Classification:
 * - AbstractClass: CharacterAI
 * - ConcreteClass: WarriorAI, ArcherAI, MageAI
 * - Template Method: takeTurn()
 * - Primitive Operations: perceiveEnvironment(), decideAction(), executeAction()
 * - Hook Operations: onTurnEnd()
 */

#ifndef GAME_AI_HPP
#define GAME_AI_HPP

#include <string>
#include <vector>
#include <memory>
#include <concepts>

namespace GameAI {

/**
 * C++20 Concept for game entities that can be targeted.
 * Demonstrates using modern C++ features with the pattern.
 */
template<typename T>
concept Targetable = requires(T t) {
    { t.getPosition() } -> std::convertible_to<std::pair<int, int>>;
    { t.isAlive() } -> std::convertible_to<bool>;
};

/**
 * Simple structure representing a game position.
 */
struct Position {
    int x{0};
    int y{0};

    // C++20 three-way comparison
    auto operator<=>(const Position&) const = default;
};

/**
 * Abstract base class for game character AI.
 *
 * The template method `takeTurn()` defines the standard AI decision loop:
 * perceive -> decide -> act -> recover
 */
class CharacterAI {
public:
    explicit CharacterAI(std::string name);
    virtual ~CharacterAI() = default;

    /**
     * TEMPLATE METHOD
     * ---------------
     * Defines the AI turn structure. All characters follow this loop,
     * but each character type implements the steps differently.
     */
    void takeTurn();

    [[nodiscard]] const std::string& getName() const { return name_; }

protected:
    // -------------------------------------------------------------------------
    // PRIMITIVE OPERATIONS
    // -------------------------------------------------------------------------

    /**
     * Scan the environment for threats and opportunities.
     * Different AI types have different perception ranges and abilities.
     */
    [[nodiscard]] virtual std::vector<std::string> perceiveEnvironment() = 0;

    /**
     * Decide what action to take based on perceived information.
     * This is where AI personality and tactics are expressed.
     */
    [[nodiscard]] virtual std::string decideAction(const std::vector<std::string>& threats) = 0;

    /**
     * Execute the chosen action.
     * Implementation depends on what capabilities the character has.
     */
    virtual void executeAction(const std::string& action) = 0;

    // -------------------------------------------------------------------------
    // HOOK METHOD
    // -------------------------------------------------------------------------

    /**
     * Called at the end of each turn. Default does nothing.
     * Subclasses can override for special end-of-turn effects.
     */
    virtual void onTurnEnd();

    std::string name_;
    Position position_{0, 0};
    int health_{100};
};

/**
 * Warrior AI - Aggressive melee fighter.
 * Prioritizes close combat and direct confrontation.
 */
class WarriorAI : public CharacterAI {
public:
    WarriorAI();

protected:
    [[nodiscard]] std::vector<std::string> perceiveEnvironment() override;
    [[nodiscard]] std::string decideAction(const std::vector<std::string>& threats) override;
    void executeAction(const std::string& action) override;
    void onTurnEnd() override;
};

/**
 * Archer AI - Ranged attacker with hit-and-run tactics.
 * Prefers keeping distance while dealing damage.
 */
class ArcherAI : public CharacterAI {
public:
    ArcherAI();

protected:
    [[nodiscard]] std::vector<std::string> perceiveEnvironment() override;
    [[nodiscard]] std::string decideAction(const std::vector<std::string>& threats) override;
    void executeAction(const std::string& action) override;
};

/**
 * Mage AI - Powerful but fragile spellcaster.
 * Uses magic but must manage mana resources.
 */
class MageAI : public CharacterAI {
public:
    MageAI();

protected:
    [[nodiscard]] std::vector<std::string> perceiveEnvironment() override;
    [[nodiscard]] std::string decideAction(const std::vector<std::string>& threats) override;
    void executeAction(const std::string& action) override;
    void onTurnEnd() override;

private:
    int mana_;
};

/**
 * Demonstration function that shows the pattern in action.
 */
void demonstrate();

} // namespace GameAI

#endif // GAME_AI_HPP
