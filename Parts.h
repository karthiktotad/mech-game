#pragma once

#include <string>

using namespace std;

struct Weapon {
    string name;
    int attack;
    int heat;
    int energyCost;
};

struct Armor {
    string name;
    int hpBonus;
    int defense;
};

struct CPU {
    string name;
    int hackPower;
    int firewall;
    int speed; // initiative
};

struct Reactor {
    string name;
    int energyMax;
    int energyRegen;
    int heatCapacity;
};

namespace PresetParts {
    // Weapons
    extern const Weapon LASER;
    extern const Weapon ROCKET;
    extern const Weapon EMP;

    // Armors
    extern const Armor REACTIVE;
    extern const Armor LIGHT;
    extern const Armor REFLECTIVE;

    // CPUs
    extern const CPU BASIC_CPU;
    extern const CPU HACKER_CPU;
    extern const CPU SPEED_CPU;

    // Reactors
    extern const Reactor STANDARD;
    extern const Reactor HIGH_CAP;
    extern const Reactor COOLING;
}

