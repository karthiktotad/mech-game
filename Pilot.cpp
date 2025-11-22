#include "Pilot.h"
#include "Utils.h"
#include "TemplateUtils.h"

#include <iostream>
#include <limits>

using namespace std;

Action HumanPilot::chooseAction(const Mech& self, const Mech& enemy) {
    (void)self; (void)enemy;
    while (true) {
        cout << "Choose action (1=Attack, 2=Defend, 3=Hack, 4=Repair, 5=Cool, 6=Charge, H=Help): ";
        int k = Utils::getchBlocking();
        char c = static_cast<char>(k);
        cout << "\n";
        if (c == 'h' || c == 'H') {
            cout << "\n=== Help: Combat Nexus ===\n";
            cout << "- Goal: Destroy enemy Mech (HP <= 0) or cause critical overheat.\n";
            cout << "- Energy: Needed for most actions. If 0, you will stall next turn.\n";
            cout << "- Heat: High heat risks overheating; use Cool Down to reduce.\n";
            cout << "- Actions:\n";
            cout << "  1 Attack: Deal damage; costs energy; adds heat.\n";
            cout << "  2 Defend: Reduce incoming damage; small energy gain.\n";
            cout << "  3 Hack: Chance to disable weapon, drain energy, or invert next command.\n";
            cout << "  4 Repair: Recover HP; costs energy; adds some heat.\n";
            cout << "  5 Cool: Reduce heat.\n";
            cout << "  6 Charge: Gain energy; may add heat.\n";
            cout << "- Turns resolve simultaneously; CPU speed breaks ties.\n";
            cout << "Press Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            continue;
        }
        if (c == '1') return Action::Attack;
        if (c == '2') return Action::Defend;
        if (c == '3') return Action::Hack;
        if (c == '4') return Action::Repair;
        if (c == '5') return Action::CoolDown;
        if (c == '6') return Action::Charge;
        cout << "Invalid. Try again.\n";
    }
}

Action AIPilot::chooseAction(const Mech& self, const Mech& enemy) {
    // Heuristics per difficulty
    // TEMPLATES: Using clamp template function to ensure percentages are valid
    int heatMax = max(1, self.getHeatMax());
    int energyMax = max(1, self.getEnergyMax());
    int enemyHpMax = max(1, enemy.getHPMax());
    
    int heatPct = clamp((self.getHeat() * 100) / heatMax, 0, 100);
    int energyPct = clamp((self.getEnergy() * 100) / energyMax, 0, 100);
    int enemyHpPct = clamp((enemy.getHP() * 100) / enemyHpMax, 0, 100);

    if (difficulty == AIDifficulty::Easy) {
        int r = Utils::randInt(1, 100);
        if (r <= 35) return Action::Attack;
        if (r <= 55) return Action::Defend;
        if (r <= 70) return Action::Hack;
        if (r <= 82) return Action::Repair;
        if (r <= 92) return Action::CoolDown;
        return Action::Charge;
    }

    if (difficulty == AIDifficulty::Normal) {
        if (heatPct > 70) return Action::CoolDown;
        if (energyPct < 20) return Action::Charge;
        if (enemyHpPct < 30) return Action::Attack;
        int r = Utils::randInt(1, 100);
        if (r <= 20) return Action::Hack;
        if (r <= 55) return Action::Attack;
        if (r <= 75) return Action::Defend;
        return Action::Repair;
    }

    // Hard
    if (heatPct > 70) return Action::CoolDown;
    if (energyPct < 20) return Action::Charge;
    if (enemyHpPct < 30) return Action::Attack;
    // If firewall advantage
    if (self.getCPU().hackPower >= enemy.getCPU().firewall + 2) {
        if (Utils::randInt(1, 100) <= 40) return Action::Hack;
    }
    // Weighted to counter likely choices
    int r = Utils::randInt(1, 100);
    if (r <= 50) return Action::Attack;
    if (r <= 75) return Action::Defend;
    if (r <= 85) return Action::Repair;
    return Action::Hack;
}

