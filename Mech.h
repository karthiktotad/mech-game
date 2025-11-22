#pragma once

#include "Parts.h"
#include <string>

using namespace std;

enum class Action { Attack, Defend, Hack, Repair, CoolDown, Charge };

struct HackStatus {
    bool disableWeaponNext = false;
    bool invertNextCommand = false;
    int energyDrain = 0; // applied at round start
};

class Mech {
public:
    Mech(string pilotName, Weapon w, Armor a, CPU c, Reactor r);

    // Round lifecycle
    void startRound();
    void applyOverheat();

    // Actions
    int doAttack();
    int doDefend();
    bool tryHack(const Mech& enemy, HackStatus& outEffect) const;
    int doRepair();
    int doCoolDown();
    int doCharge();

    // State
    bool isDestroyed() const;
    bool isOverheated() const;

    // Accessors
    const string& getName() const; // pilot name
    const Weapon& getWeapon() const;
    const Armor& getArmor() const;
    const CPU& getCPU() const;
    const Reactor& getReactor() const;

    int getHP() const; int getHPMax() const;
    int getEnergy() const; int getEnergyMax() const;
    int getHeat() const; int getHeatMax() const;

    void takeDamage(int dmg);
    void addHeat(int h);
    void addEnergy(int e);

    HackStatus hackIncoming; // effects to apply at startRound

    // OPERATOR OVERLOADING: Compare mechs by power level
    bool operator>(const Mech& other) const;  // Compare by total power
    bool operator<(const Mech& other) const;  // Compare by total power
    bool operator==(const Mech& other) const; // Compare by name and stats
    int getPowerLevel() const; // Helper to calculate power level

private:
    string pilotName;
    Weapon weapon;
    Armor armor;
    CPU cpu;
    Reactor reactor;

    int hp;
    int energy;
    int heat;
};

