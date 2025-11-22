#pragma once

#include <memory>
#include <vector>
#include <string>

using namespace std;

#include "Renderer.h"
#include "Mech.h"
#include "Pilot.h"
#include "TemplateUtils.h"

enum class GameMode { PvP, PvE, EvE };

class GameController {
public:
    GameController();

    void run();

private:
    void showMainMenu();
    void showHelpScreen();

    // Nexus flow
    void setupNexus(GameMode mode);
    void nexusLoop();

    Renderer renderer;
    GameMode mode;

    // Nexus state
    unique_ptr<Mech> leftMech;
    unique_ptr<Mech> rightMech;
    unique_ptr<Pilot> leftPilot;
    unique_ptr<Pilot> rightPilot;
    
    // TEMPLATES: Using GameCollection template to track damage per round
    GameCollection<int> damageHistory;
};

