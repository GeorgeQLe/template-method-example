/**
 * Template Method Pattern - Example 2: Game AI Framework
 * Implementation file
 */

#include "game_ai.hpp"
#include "compat.hpp"
#include <iostream>
#include <algorithm>

namespace GameAI {

// =============================================================================
// CharacterAI Base Class Implementation
// =============================================================================

CharacterAI::CharacterAI(std::string name) : name_(std::move(name)) {}

void CharacterAI::takeTurn() {
    std::cout << compat::format("\n--- {} is taking a turn ---\n", name_);

    // Step 1: Gather information about the environment
    auto threats = perceiveEnvironment();

    // Step 2: Make a decision based on perception
    auto action = decideAction(threats);

    // Step 3: Execute the chosen action
    executeAction(action);

    // Step 4: Hook - optional end-of-turn processing
    onTurnEnd();

    std::cout << compat::format("--- {} finished turn ---\n", name_);
}

void CharacterAI::onTurnEnd() {
    // Hook: Optional cleanup or state update
}

// =============================================================================
// WarriorAI Implementation
// =============================================================================

WarriorAI::WarriorAI() : CharacterAI("Warrior") {}

std::vector<std::string> WarriorAI::perceiveEnvironment() {
    std::cout << "  [Warrior] Scanning for nearby enemies (short range)...\n";
    return {"enemy_goblin", "enemy_orc"};  // Simulated threats
}

std::string WarriorAI::decideAction(const std::vector<std::string>& threats) {
    std::cout << compat::format("  [Warrior] Found {} threats. Choosing aggressive action...\n",
                              threats.size());
    // Warriors prefer direct combat
    if (!threats.empty()) {
        return "CHARGE_AND_ATTACK";
    }
    return "PATROL";
}

void WarriorAI::executeAction(const std::string& action) {
    if (action == "CHARGE_AND_ATTACK") {
        std::cout << "  [Warrior] *CHARGES* into battle with sword raised!\n";
        std::cout << "  [Warrior] Deals heavy melee damage!\n";
    } else {
        std::cout << "  [Warrior] Patrolling the area vigilantly.\n";
    }
}

void WarriorAI::onTurnEnd() {
    std::cout << "  [Warrior] Assumes defensive stance.\n";
}

// =============================================================================
// ArcherAI Implementation
// =============================================================================

ArcherAI::ArcherAI() : CharacterAI("Archer") {}

std::vector<std::string> ArcherAI::perceiveEnvironment() {
    std::cout << "  [Archer] Surveying battlefield (long range vision)...\n";
    // Archers can see further
    return {"enemy_goblin", "enemy_troll", "enemy_skeleton"};
}

std::string ArcherAI::decideAction(const std::vector<std::string>& threats) {
    std::cout << compat::format("  [Archer] Spotted {} targets. Prioritizing distant ones...\n",
                              threats.size());
    // Archers prefer ranged combat
    if (threats.size() > 2) {
        return "MULTI_SHOT";
    } else if (!threats.empty()) {
        return "AIMED_SHOT";
    }
    return "FIND_VANTAGE_POINT";
}

void ArcherAI::executeAction(const std::string& action) {
    if (action == "MULTI_SHOT") {
        std::cout << "  [Archer] Fires a volley of arrows at multiple targets!\n";
    } else if (action == "AIMED_SHOT") {
        std::cout << "  [Archer] Takes careful aim... *TWANG* Critical hit!\n";
    } else {
        std::cout << "  [Archer] Climbs to higher ground for better shots.\n";
    }
}

// =============================================================================
// MageAI Implementation
// =============================================================================

MageAI::MageAI() : CharacterAI("Mage"), mana_(100) {}

std::vector<std::string> MageAI::perceiveEnvironment() {
    std::cout << "  [Mage] Sensing magical auras and life forces...\n";
    // Mages can sense hidden enemies
    return {"enemy_shadow", "enemy_elemental"};
}

std::string MageAI::decideAction(const std::vector<std::string>& threats) {
    std::cout << compat::format("  [Mage] Analyzing {} threats. Mana: {}/100\n",
                              threats.size(), mana_);

    // Mages must balance power with mana conservation
    if (mana_ < 20) {
        return "MEDITATE";
    } else if (threats.size() > 1) {
        return "FIREBALL";
    } else if (!threats.empty()) {
        return "MAGIC_MISSILE";
    }
    return "STUDY_ARCANE";
}

void MageAI::executeAction(const std::string& action) {
    if (action == "FIREBALL") {
        std::cout << "  [Mage] *Channels arcane energy* FIREBALL! (Area damage)\n";
        mana_ -= 30;
    } else if (action == "MAGIC_MISSILE") {
        std::cout << "  [Mage] Launches homing magic missiles!\n";
        mana_ -= 15;
    } else if (action == "MEDITATE") {
        std::cout << "  [Mage] Meditating to restore mana...\n";
        mana_ += 25;
    } else {
        std::cout << "  [Mage] Studies ancient tomes for new spells.\n";
    }
}

void MageAI::onTurnEnd() {
    // Mages regenerate a small amount of mana each turn
    mana_ = std::min(100, mana_ + 5);
    std::cout << compat::format("  [Mage] Mana regenerated. Current: {}/100\n", mana_);
}

// =============================================================================
// Demonstration
// =============================================================================

void demonstrate() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "EXAMPLE 2: Game AI Framework\n";
    std::cout << std::string(70, '=') << "\n";

    // Create different AI characters
    std::vector<std::unique_ptr<CharacterAI>> party;
    party.push_back(std::make_unique<WarriorAI>());
    party.push_back(std::make_unique<ArcherAI>());
    party.push_back(std::make_unique<MageAI>());

    // Simulate a combat round - each character uses the same takeTurn() template
    std::cout << "\n*** COMBAT ROUND 1 ***\n";
    for (auto& character : party) {
        character->takeTurn();
    }
}

} // namespace GameAI
