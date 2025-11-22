#include "Renderer.h"
#include "Mech.h"
#include "Utils.h"
#include "Exceptions.h"

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// === KEEP ORIGINAL SPRITES EXACTLY (user requested) ===
// Left idle sprite (original)
static vector<string> spriteLeftIdle() {
    return {
        "  O  ",
        " /|> ",
        " / \\",
    };
}

// Right idle sprite (original)
static vector<string> spriteRightIdle() {
    return {
        "  O  ",
        " <|\\ ",
        " / \\",
    };
}

// small bar helper
static string pctBar(int val, int max, int width=12) {
    if (max <= 0) return string(width, ' ');
    int filled = (val * width) / max;
    string s;
    for (int i = 0; i < width; ++i) s += (i < filled ? '|' : ' ');
    return s;
}

static string badge(const string& text, Utils::Color c) {
    return Utils::color("[" + text + "]", c);
}

void Renderer::drawMechs(const Mech& left,
                         const Mech& right,
                         const string& banner,
                         bool hitLeft,
                         bool hitRight) const {
    Utils::clearScreen();

    // Determine which side is likely the human player (simple heuristic)
    bool leftIsPlayer = false;
    string lname = left.getName();
    string rname = right.getName();
    if (lname.find("You") != string::npos || lname.find("P1") != string::npos || lname.find("Player") != string::npos) leftIsPlayer = true;
    if (rname.find("You") != string::npos || rname.find("P1") != string::npos || rname.find("Player") != string::npos) leftIsPlayer = false;

    // Colors
    Utils::Color leftNameCol = leftIsPlayer ? Utils::Color::Cyan : Utils::Color::Magenta;
    Utils::Color rightNameCol = leftIsPlayer ? Utils::Color::Magenta : Utils::Color::Cyan;
    Utils::Color playerBadgeCol = Utils::Color::Green;
    Utils::Color enemyBadgeCol = Utils::Color::Red;

    // Stats
    int lHP = left.getHP(), lHPMax = left.getHPMax();
    int lEN = left.getEnergy(), lENMax = left.getEnergyMax();
    int lHT = left.getHeat(), lHTMax = left.getHeatMax();

    int rHP = right.getHP(), rHPMax = right.getHPMax();
    int rEN = right.getEnergy(), rENMax = right.getEnergyMax();
    int rHT = right.getHeat(), rHTMax = right.getHeatMax();

    // Color thresholds
    auto pctColor = [](int val, int max) -> Utils::Color {
        // EXCEPTION HANDLING: Prevent division by zero
        try {
            if (max <= 0) {
                throw DivisionByZeroException("Cannot calculate percentage with max <= 0");
            }
            int pct = (val * 100) / max;
            if (pct <= 30) return Utils::Color::Red;
            if (pct <= 60) return Utils::Color::Yellow;
            return Utils::Color::Green;
        } catch (const DivisionByZeroException& e) {
            // Return default color if division fails
            return Utils::Color::White;
        }
    };

    // Header HUD (color-coded numbers and bars)
    string leftLabel = Utils::color(left.getName(), leftNameCol);
    string rightLabel = Utils::color(right.getName(), rightNameCol);
    string leftBadge = leftIsPlayer ? badge("PLAYER", playerBadgeCol) : badge("ENEMY", enemyBadgeCol);
    string rightBadge = leftIsPlayer ? badge("ENEMY", enemyBadgeCol) : badge("PLAYER", playerBadgeCol);

    cout << Utils::color("==================================================", Utils::Color::White) << "\n";

    cout << leftLabel << " " << leftBadge << "  "
              << "HP " << Utils::color(to_string(lHP) + "/" + to_string(lHPMax), pctColor(lHP,lHPMax))
              << " [" << Utils::color(pctBar(lHP, lHPMax, 10), Utils::Color::White) << "]  "
              << "EN " << Utils::color(to_string(lEN) + "/" + to_string(lENMax), pctColor(lEN,lENMax))
              << " [" << Utils::color(pctBar(lEN, lENMax, 8), Utils::Color::White) << "]  "
              << "HT " << Utils::color(to_string(lHT) + "/" + to_string(lHTMax), (lHT * 100 / max(1,lHTMax) >= 70 ? Utils::Color::Yellow : Utils::Color::Green))
              << "\n";

    cout << setw(46) << ::right << Utils::color("VS", Utils::Color::White) << "\n";

    cout << rightLabel << " " << rightBadge << "  "
              << "HP " << Utils::color(to_string(rHP) + "/" + to_string(rHPMax), pctColor(rHP,rHPMax))
              << " [" << Utils::color(pctBar(rHP, rHPMax, 10), Utils::Color::White) << "]  "
              << "EN " << Utils::color(to_string(rEN) + "/" + to_string(rENMax), pctColor(rEN,rENMax))
              << " [" << Utils::color(pctBar(rEN, rENMax, 8), Utils::Color::White) << "]  "
              << "HT " << Utils::color(to_string(rHT) + "/" + to_string(rHTMax), (rHT * 100 / max(1,rHTMax) >= 70 ? Utils::Color::Yellow : Utils::Color::Green))
              << "\n";

    cout << Utils::color("==================================================", Utils::Color::White) << "\n\n";

    // Sprites (use original small sprites)
    auto L = spriteLeftIdle();
    auto R = spriteRightIdle();
    string space(20, ' ');
    for (size_t i = 0; i < L.size(); ++i) {
        string leftS = L[i];
        string rightS = R[i];

        // Hit tint: tint the sprite red if hit (full line tint for clarity)
        if (hitLeft) leftS = Utils::color(leftS, Utils::Color::Red);
        else leftS = Utils::color(leftS, leftNameCol);

        if (hitRight) rightS = Utils::color(rightS, Utils::Color::Red);
        else rightS = Utils::color(rightS, rightNameCol);

        cout << leftS << space << rightS << "\n";
    }

    if (!banner.empty()) {
        cout << "\n" << Utils::color(banner, Utils::Color::Yellow) << "\n";
    }

    cout << "\nActions: "
              << Utils::color("1", Utils::Color::Green) << "=Attack, "
              << Utils::color("2", Utils::Color::Cyan) << "=Defend, "
              << Utils::color("3", Utils::Color::Yellow) << "=Hack, "
              << Utils::color("4", Utils::Color::Green) << "=Repair, "
              << Utils::color("5", Utils::Color::Blue) << "=Cool, "
              << Utils::color("6", Utils::Color::Magenta) << "=Charge\n";
}
