#pragma once
#include <string>

class Audio {
public:
    bool init() { return true; }
    void play(const std::string&) {}
    void loop(const std::string&, bool) {}
};
