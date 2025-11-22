#pragma once

#include <memory>
#include <vector>
#include <string>

using namespace std;

class Mech;

class Renderer {
public:
    void drawMechs(const Mech& left,
                   const Mech& right,
                   const string& banner = "",
                   bool hitLeft = false,
                   bool hitRight = false) const;
};

