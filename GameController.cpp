#include "GameController.h"
#include "Renderer.h"
#include "Utils.h"
#include "Parts.h"
#include "Mech.h"
#include "Pilot.h"
#include "Exceptions.h"

#include <iostream>
#include <limits>

using namespace std;

GameController::GameController()
    : mode(GameMode::PvP) {}

void GameController::run() {
    while (true) {
        showMainMenu();
        // Use new Nexus flow
        setupNexus(mode);
        nexusLoop();
        cout << "\nPlay again? (y/n): ";
        char c; cin >> c; if (c != 'y' && c != 'Y') break;
    }
}

void GameController::showMainMenu() {
    Utils::clearScreen();
    cout << "==============================\n";
    cout << "        BATTLE COMBAT        \n";
    cout << "==============================\n\n";
    cout << "1) Player vs Player (PvP)\n";
    cout << "2) Player vs AI (PvE)\n";
    cout << "3) AI vs AI (Simulation)\n";
    cout << "4) Help\n";
    while (true) {
        cout << "Choose option (1-4): ";
        int k = Utils::getchBlocking(); char choice = static_cast<char>(k);
        cout << "\n";
        if (choice == '1') { mode = GameMode::PvP; break; }
        if (choice == '2') { mode = GameMode::PvE; break; }
        if (choice == '3') { mode = GameMode::EvE; break; }
        if (choice == '4') { showHelpScreen(); Utils::clearScreen(); continue; }
        cout << "Invalid. Try again.\n";
    }
}

void GameController::showHelpScreen() {
    Utils::clearScreen();
    cout << "=== Help: Combat Nexus ===\n\n";
    cout << "Modes:\n  1) PvP: Two humans alternate\n  2) PvE: You vs CPU\n  3) AI vs AI: Spectate\n\n";
    cout << "Setup:\n  Choose Weapon, Armor, CPU, Reactor\n  Presets define HP, energy, heat cap, hack/firewall, speed\n\n";
    cout << "Turn Flow:\n  Both sides choose: 1 Attack, 2 Defend, 3 Hack, 4 Repair, 5 Cool, 6 Charge\n  Resolve simultaneously; CPU speed breaks ties\n\n";
    cout << "Systems:\n  Energy: spent by actions; at 0 you may stall\n  Heat: builds up; over cap causes penalties\n  Hack: may disable weapon, drain energy, invert next command\n\n";
    cout << "Tips:\n  - Watch heat/energy to avoid stalling/overheating\n  - Hack when you have CPU advantage\n  - Rockets hit hard but run hot; Laser is efficient\n\n";
    cout << "Controls:\n  During turns, enter 1-6. You can press 'H' at your prompt for help.\n\n";
    cout << "Press Enter to return to menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


static Weapon chooseWeaponPrompt() {
    cout << "Choose Weapon: 1) Laser  2) Rocket  3) EMP : ";
    int k = Utils::getchBlocking(); char c = static_cast<char>(k); cout << "\n";
    if (c == '2') return PresetParts::ROCKET;
    if (c == '3') return PresetParts::EMP;
    return PresetParts::LASER;
}
static Armor chooseArmorPrompt() {
    cout << "Choose Armor: 1) Reactive  2) Light  3) Reflective : ";
    int k = Utils::getchBlocking(); char c = static_cast<char>(k); cout << "\n";
    if (c == '2') return PresetParts::LIGHT;
    if (c == '3') return PresetParts::REFLECTIVE;
    return PresetParts::REACTIVE;
}
static CPU chooseCpuPrompt() {
    cout << "Choose CPU: 1) Basic  2) Hacker  3) Speed : ";
    int k = Utils::getchBlocking(); char c = static_cast<char>(k); cout << "\n";
    if (c == '2') return PresetParts::HACKER_CPU;
    if (c == '3') return PresetParts::SPEED_CPU;
    return PresetParts::BASIC_CPU;
}
static Reactor chooseReactorPrompt() {
    cout << "Choose Reactor: 1) Standard  2) HighCap  3) Cooling : ";
    int k = Utils::getchBlocking(); char c = static_cast<char>(k); cout << "\n";
    if (c == '2') return PresetParts::HIGH_CAP;
    if (c == '3') return PresetParts::COOLING;
    return PresetParts::STANDARD;
}

void GameController::setupNexus(GameMode m) {
    mode = m;
    leftMech.reset(); rightMech.reset(); leftPilot.reset(); rightPilot.reset();
    // TEMPLATES: Clear damage history for new game
    damageHistory.clear();
    if (mode == GameMode::PvP) {
        cout << "\n== P1 Build ==\n";
        auto w1 = chooseWeaponPrompt(); auto a1 = chooseArmorPrompt(); auto c1 = chooseCpuPrompt(); auto r1 = chooseReactorPrompt();
        cout << "\n== P2 Build ==\n";
        auto w2 = chooseWeaponPrompt(); auto a2 = chooseArmorPrompt(); auto c2 = chooseCpuPrompt(); auto r2 = chooseReactorPrompt();
        leftMech = make_unique<Mech>("P1", w1, a1, c1, r1);
        rightMech = make_unique<Mech>("P2", w2, a2, c2, r2);
        leftPilot = make_unique<HumanPilot>();
        rightPilot = make_unique<HumanPilot>();
    } else if (mode == GameMode::PvE) {
        cout << "\n== Player Build ==\n";
        auto w1 = chooseWeaponPrompt(); auto a1 = chooseArmorPrompt(); auto c1 = chooseCpuPrompt(); auto r1 = chooseReactorPrompt();
        // AI random preset
        int rw = Utils::randInt(1,3), ra = Utils::randInt(1,3), rc = Utils::randInt(1,3), rr = Utils::randInt(1,3);
        auto w2 = (rw==1?PresetParts::LASER:rw==2?PresetParts::ROCKET:PresetParts::EMP);
        auto a2 = (ra==1?PresetParts::REACTIVE:ra==2?PresetParts::LIGHT:PresetParts::REFLECTIVE);
        auto c2 = (rc==1?PresetParts::BASIC_CPU:rc==2?PresetParts::HACKER_CPU:PresetParts::SPEED_CPU);
        auto r2 = (rr==1?PresetParts::STANDARD:rr==2?PresetParts::HIGH_CAP:PresetParts::COOLING);
        cout << "Choose AI difficulty (1=Easy, 2=Normal, 3=Hard): "; int kd = Utils::getchBlocking(); char dc = static_cast<char>(kd); cout << "\n"; int d = (dc=='3'?3:(dc=='2'?2:1)); AIDifficulty diff = (d==3?AIDifficulty::Hard:(d==2?AIDifficulty::Normal:AIDifficulty::Easy));
        leftMech = make_unique<Mech>("You", w1, a1, c1, r1);
        rightMech = make_unique<Mech>("CPU", w2, a2, c2, r2);
        leftPilot = make_unique<HumanPilot>();
        rightPilot = make_unique<AIPilot>(diff);
    } else { // EvE
        // Both random, ask difficulty for Left/Right
        auto rndW = [](){ int x=Utils::randInt(1,3); return x==1?PresetParts::LASER:x==2?PresetParts::ROCKET:PresetParts::EMP; };
        auto rndA = [](){ int x=Utils::randInt(1,3); return x==1?PresetParts::REACTIVE:x==2?PresetParts::LIGHT:PresetParts::REFLECTIVE; };
        auto rndC = [](){ int x=Utils::randInt(1,3); return x==1?PresetParts::BASIC_CPU:x==2?PresetParts::HACKER_CPU:PresetParts::SPEED_CPU; };
        auto rndR = [](){ int x=Utils::randInt(1,3); return x==1?PresetParts::STANDARD:x==2?PresetParts::HIGH_CAP:PresetParts::COOLING; };
        leftMech = make_unique<Mech>("AI-A", rndW(), rndA(), rndC(), rndR());
        rightMech = make_unique<Mech>("AI-B", rndW(), rndA(), rndC(), rndR());
        cout << "Left AI difficulty (1/2/3): "; int kl = Utils::getchBlocking(); char cl = static_cast<char>(kl); cout << "\n"; int dl = (cl=='3'?3:(cl=='2'?2:1));
        cout << "Right AI difficulty (1/2/3): "; int kr = Utils::getchBlocking(); char cr = static_cast<char>(kr); cout << "\n"; int dr = (cr=='3'?3:(cr=='2'?2:1));
        leftPilot = make_unique<AIPilot>(dl==3?AIDifficulty::Hard:(dl==2?AIDifficulty::Normal:AIDifficulty::Easy));
        rightPilot = make_unique<AIPilot>(dr==3?AIDifficulty::Hard:(dr==2?AIDifficulty::Normal:AIDifficulty::Easy));
    }
}

static Action invertAction(Action a) {
    switch (a) {
        case Action::Attack: return Action::Defend;
        case Action::Defend: return Action::Attack;
        case Action::Hack: return Action::Charge;
        case Action::Repair: return Action::Attack;
        case Action::CoolDown: return Action::Attack;
        case Action::Charge: return Action::Hack;
    }
    return Action::Attack;
}

void GameController::nexusLoop() {
    while (!leftMech->isDestroyed() && !rightMech->isDestroyed()) {
        renderer.drawMechs(*leftMech, *rightMech);

        // Start of round effects
        leftMech->startRound();
        rightMech->startRound();

        // Choose actions
        Action leftAct = leftPilot->chooseAction(*leftMech, *rightMech);
        Action rightAct = rightPilot->chooseAction(*rightMech, *leftMech);

        // Apply invert if hacked previous round
        if (leftMech->hackIncoming.invertNextCommand) leftAct = invertAction(leftAct);
        if (rightMech->hackIncoming.invertNextCommand) rightAct = invertAction(rightAct);

        // Simultaneous resolution with initiative (speed)
        bool leftFirst = leftMech->getCPU().speed >= rightMech->getCPU().speed;

        int dmgToR = 0, dmgToL = 0;
        int defL = 0, defR = 0;
        string log;

        auto resolveAct = [&](bool leftSide){
            // EXCEPTION HANDLING: Wrap action resolution in try-catch
            try {
                Mech& self = leftSide ? *leftMech : *rightMech;
                Mech& foe  = leftSide ? *rightMech : *leftMech;
                Action act = leftSide ? leftAct : rightAct;
                
                // Validate mechs are not destroyed before actions
                if (self.isDestroyed() || foe.isDestroyed()) {
                    throw InvalidStateException("Cannot perform action - mech is destroyed");
                }
                
                if (act == Action::Attack) {
                    int d = self.doAttack();
                    if (leftSide) dmgToR += d; else dmgToL += d;
                    log += self.getName() + " attacks!  ";
                } else if (act == Action::Defend) {
                    int v = self.doDefend();
                    if (leftSide) defL += v; else defR += v;
                    log += self.getName() + " defends.  ";
                } else if (act == Action::Hack) {
                    HackStatus eff{}; bool ok = self.tryHack(foe, eff);
                    if (ok) {
                        foe.hackIncoming.disableWeaponNext = foe.hackIncoming.disableWeaponNext || eff.disableWeaponNext;
                        foe.hackIncoming.invertNextCommand = foe.hackIncoming.invertNextCommand || eff.invertNextCommand;
                        foe.hackIncoming.energyDrain += eff.energyDrain;
                        log += self.getName() + " hacks successfully!  ";
                    } else {
                        log += self.getName() + " hack failed.  ";
                    }
                } else if (act == Action::Repair) {
                    int v = self.doRepair();
                    log += self.getName() + " repairs "+to_string(v)+".  ";
                } else if (act == Action::CoolDown) {
                    int v = self.doCoolDown();
                    log += self.getName() + " cools "+to_string(v)+".  ";
                } else if (act == Action::Charge) {
                    int v = self.doCharge();
                    log += self.getName() + " charges +"+to_string(v)+" EN.  ";
                } else {
                    throw InvalidActionException("Unknown action type");
                }
            } catch (const GameException& e) {
                // Handle exception - log error message
                log += " [Error: " + string(e.what()) + "] ";
            }
        };

        if (leftFirst) { resolveAct(true); resolveAct(false); }
        else { resolveAct(false); resolveAct(true); }

        // Apply damage reduced by defenses
        int finalDmgR = max(0, dmgToR - defR);
        int finalDmgL = max(0, dmgToL - defL);
        if (dmgToR > 0) rightMech->takeDamage(finalDmgR);
        if (dmgToL > 0) leftMech->takeDamage(finalDmgL);
        
        // TEMPLATES: Track damage using GameCollection template
        if (finalDmgR > 0) damageHistory.add(finalDmgR);
        if (finalDmgL > 0) damageHistory.add(finalDmgL);

        // Overheat checks
        leftMech->applyOverheat();
        rightMech->applyOverheat();

        // Show hit flashes when damage occurred
        renderer.drawMechs(*leftMech, *rightMech, log, dmgToL > 0, dmgToR > 0);
        Utils::sleepMs(250);

        // Clear one-time hack flags
        leftMech->hackIncoming.disableWeaponNext = false;
        leftMech->hackIncoming.invertNextCommand = false;
        leftMech->hackIncoming.energyDrain = 0;
        rightMech->hackIncoming.disableWeaponNext = false;
        rightMech->hackIncoming.invertNextCommand = false;
        rightMech->hackIncoming.energyDrain = 0;
    }

    string endMsg = (leftMech->isDestroyed() ? rightMech->getName() : leftMech->getName()) + string(" wins!");
    renderer.drawMechs(*leftMech, *rightMech, endMsg);
    cout << "\nPress Enter to return to menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

