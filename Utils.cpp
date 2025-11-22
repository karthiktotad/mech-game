#include "Utils.h"

#include <chrono>
#include <thread>
#include <iostream>
#include <cstdlib>

using namespace std;

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#endif
#ifndef _WIN32
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#endif

namespace Utils {

void clearScreen() {
#ifdef _WIN32
    // Prefer ANSI clear to reduce flicker (modern Windows terminals support ANSI)
    cout << "\x1B[2J\x1B[H";
    cout.flush();
#else
    cout << "\x1B[2J\x1B[H";
    cout.flush();
#endif
}

void sleepMs(int ms) {
#ifdef _WIN32
    Sleep(static_cast<DWORD>(ms));
#else
    this_thread::sleep_for(chrono::milliseconds(ms));
#endif
}

mt19937& rng() {
    static mt19937 engine{random_device{}()};
    return engine;
}

int randInt(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(rng());
}

string center(const string& text, int width) {
    if (static_cast<int>(text.size()) >= width) return text;
    int pad = (width - static_cast<int>(text.size())) / 2;
    return string(pad, ' ') + text;
}

int pollKey() {
#ifdef _WIN32
    if (_kbhit()) {
        int c = _getch();
        return c;
    }
    return 0;
#else
    // POSIX: use select on stdin without blocking
    fd_set rfds;
    struct timeval tv;
    FD_ZERO(&rfds);
    FD_SET(0, &rfds);
    tv.tv_sec = 0; tv.tv_usec = 0;
    int r = select(1, &rfds, nullptr, nullptr, &tv);
    if (r > 0 && FD_ISSET(0, &rfds)) {
        int c = getchar();
        return c;
    }
    return 0;
#endif
}

int getchBlocking() {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
#endif
}

// -------------------- ANSI color helpers --------------------

static const char* colorCode(Color c) {
    switch (c) {
        case Color::Black:   return "\x1B[30m";
        case Color::Red:     return "\x1B[31m";
        case Color::Green:   return "\x1B[32m";
        case Color::Yellow:  return "\x1B[33m";
        case Color::Blue:    return "\x1B[34m";
        case Color::Magenta: return "\x1B[35m";
        case Color::Cyan:    return "\x1B[36m";
        case Color::White:   return "\x1B[37m";
        case Color::Reset:   return "\x1B[0m";
        default:             return "\x1B[0m";
    }
}

bool supportsAnsi() {
#ifdef _WIN32
    // Assume modern Windows 10+ terminal; if you need robust detection, enable VT mode in main.
    return true;
#else
    const char* term = getenv("TERM");
    if (!term) return false;
    string t(term);
    // Common terminals that support ANSI: xterm, vt100, linux, screen, etc.
    return t.find("xterm") != string::npos ||
           t.find("vt100") != string::npos ||
           t.find("linux") != string::npos ||
           t.find("screen") != string::npos ||
           t.find("ansi") != string::npos;
#endif
}

string color(const string& text, Color c) {
    if (!supportsAnsi()) return text;
    const char* code = colorCode(c);
    const char* reset = colorCode(Color::Reset);
    return string(code) + text + string(reset);
}

} // namespace Utils
