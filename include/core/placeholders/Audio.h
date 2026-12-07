#pragma once
// STAND-IN for Belal's audio/Audio.h (README §5.6). Used only until that file exists.
// Silent: it accepts every call and plays nothing.
#include <string>

class Audio {
public:
    bool init() { return true; }
    void play(const std::string&) {}
    void loop(const std::string&, bool) {}
};
