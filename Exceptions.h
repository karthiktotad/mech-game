#pragma once

#include <string>
#include <exception>

using namespace std;

// EXCEPTION HANDLING: Custom exception classes
class GameException : public exception {
private:
    string message;
public:
    explicit GameException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidActionException : public GameException {
public:
    explicit InvalidActionException(const string& msg) : GameException("Invalid Action: " + msg) {}
};

class DivisionByZeroException : public GameException {
public:
    explicit DivisionByZeroException(const string& msg) : GameException("Division By Zero: " + msg) {}
};

class InvalidStateException : public GameException {
public:
    explicit InvalidStateException(const string& msg) : GameException("Invalid State: " + msg) {}
};

