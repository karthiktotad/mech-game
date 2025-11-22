#pragma once

#include "Mech.h"
#include <memory>

enum class AIDifficulty { Easy, Normal, Hard };

class Pilot {
public:
    virtual ~Pilot() = default;
    virtual Action chooseAction(const Mech& self, const Mech& enemy) = 0;
};

class HumanPilot : public Pilot {
public:
    Action chooseAction(const Mech& self, const Mech& enemy) override;
};

class AIPilot : public Pilot {
public:
    explicit AIPilot(AIDifficulty d) : difficulty(d) {}
    Action chooseAction(const Mech& self, const Mech& enemy) override;
private:
    AIDifficulty difficulty;
};

