#pragma once

#include <random>
#include <string>

using namespace std;

namespace Utils {

// Cross-platform clear screen
void clearScreen();

// Sleep for milliseconds
void sleepMs(int ms);

// Global RNG engine
mt19937& rng();

// Random int in [min, max]
int randInt(int min, int max);

// Center a string within a given width
string center(const string& text, int width);

// Non-blocking key poll: returns 0 if no key, else ASCII code
int pollKey();

// Blocking single-key read (no Enter required)
int getchBlocking();

// Simple ANSI color helper
enum class Color {
    Reset,
    Black,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White
};

// Wrap text with ANSI color sequences if supported; returns original text if not supported
string color(const string& text, Color c);

// Check if terminal likely supports ANSI coloring
bool supportsAnsi();

} // namespace Utils
