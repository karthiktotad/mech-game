#include "Mech.h"
#include "Utils.h"
#include "Exceptions.h"
#include "TemplateUtils.h"

#include <algorithm>
#include <stdexcept>

using namespace std;

Mech::Mech(string pilotName, Weapon w, Armor a, CPU c, Reactor r)
    : pilotName(move(pilotName)), weapon(w), armor(a), cpu(c), reactor(r) {
    hp = 30 + armor.hpBonus;
    energy = reactor.energyMax;
    heat = 0;
    hackIncoming = {};
}

void Mech::startRound() {
    // apply energy regen
    addEnergy(reactor.energyRegen);
    // apply incoming hack effects
    if (hackIncoming.energyDrain > 0) {
        energy = max(0, energy - hackIncoming.energyDrain);
    }
    // clear for next cycle (flags applied once)
}

void Mech::applyOverheat() {
    if (heat > reactor.heatCapacity) {
        // Overheat penalty: lose HP and auto-cool
        takeDamage(3);
        heat = max(0, heat - 6);
    }
}

int Mech::doAttack() {
    if (hackIncoming.disableWeaponNext) return 0;
    if (energy < weapon.energyCost) return 0;
    energy -= weapon.energyCost;
    addHeat(weapon.heat);
    return max(0, weapon.attack - armor.defense);
}

int Mech::doDefend() {
    addEnergy(1);
    addHeat(1);
    return 3 + armor.defense;
}

bool Mech::tryHack(const Mech& enemy, HackStatus& outEffect) const {
    try {
        // EXCEPTION HANDLING: Check for invalid state
        if (isDestroyed()) {
            throw InvalidStateException("Cannot hack - mech is destroyed");
        }
        if (enemy.isDestroyed()) {
            throw InvalidStateException("Cannot hack - enemy mech is destroyed");
        }
        
        int roll = Utils::randInt(1, 100);
        int chance = 40 + (cpu.hackPower - enemy.cpu.firewall) * 5;
        if (chance < 10) chance = 10;
        if (chance > 90) chance = 90;
        if (roll <= chance) {
            int eff = Utils::randInt(1, 3);
            if (eff == 1) outEffect.disableWeaponNext = true;
            else if (eff == 2) outEffect.energyDrain = Utils::randInt(2, 5);
            else if (eff == 3) outEffect.invertNextCommand = true;
            return true;
        }
        return false;
    } catch (const GameException& e) {
        // Log exception and return false (hack fails)
        return false;
    }
}

int Mech::doRepair() {
    if (energy < 4) return 0;
    energy -= 4; addHeat(2);
    int heal = 5;
    // TEMPLATES: Using clamp template function
    int maxHP = 30 + armor.hpBonus;
    hp = clamp(hp + heal, 0, maxHP);
    return heal;
}

int Mech::doCoolDown() {
    int reduced = min(heat, 6);
    heat -= reduced;
    return reduced;
}

int Mech::doCharge() {
    int gain = 5; addEnergy(gain);
    addHeat(3);
    return gain;
}

bool Mech::isDestroyed() const { return hp <= 0; }
bool Mech::isOverheated() const { return heat > reactor.heatCapacity + 8; }

const string& Mech::getName() const { return pilotName; }
const Weapon& Mech::getWeapon() const { return weapon; }
const Armor& Mech::getArmor() const { return armor; }
const CPU& Mech::getCPU() const { return cpu; }
const Reactor& Mech::getReactor() const { return reactor; }

int Mech::getHP() const { return hp; }
int Mech::getHPMax() const { return 30 + armor.hpBonus; }
int Mech::getEnergy() const { return energy; }
int Mech::getEnergyMax() const { return reactor.energyMax; }
int Mech::getHeat() const { return heat; }
int Mech::getHeatMax() const { return reactor.heatCapacity; }

void Mech::takeDamage(int dmg) {
    // EXCEPTION HANDLING: Validate damage input
    try {
        if (dmg < 0) {
            throw InvalidActionException("Damage cannot be negative");
        }
        if (isDestroyed()) {
            throw InvalidStateException("Cannot damage destroyed mech");
        }
        hp = max(0, hp - dmg);
    } catch (const GameException& e) {
        // Handle exception - just ignore invalid damage
        // In a real game, you might want to log this
    }
}
void Mech::addHeat(int h) { heat = max(0, heat + h); }
void Mech::addEnergy(int e) { 
    // TEMPLATES: Using clamp template function
    energy = clamp(energy + e, 0, reactor.energyMax); 
}

// OPERATOR OVERLOADING: Calculate power level based on stats
int Mech::getPowerLevel() const {
    return hp + energy + (weapon.attack * 2) + (armor.defense * 2) + 
           cpu.hackPower + cpu.firewall + cpu.speed + reactor.energyMax;
}

bool Mech::operator>(const Mech& other) const {
    return getPowerLevel() > other.getPowerLevel();
}

bool Mech::operator<(const Mech& other) const {
    return getPowerLevel() < other.getPowerLevel();
}

bool Mech::operator==(const Mech& other) const {
    return pilotName == other.pilotName && 
           weapon.name == other.weapon.name &&
           armor.name == other.armor.name &&
           cpu.name == other.cpu.name &&
           reactor.name == other.reactor.name;
}

