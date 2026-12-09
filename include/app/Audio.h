#pragma once
#include <string>

class Audio {
public:
    virtual ~Audio() = default;
    virtual bool init() = 0;
    virtual void play(const std::string& name) = 0;
    virtual void loop(const std::string& name, bool on) = 0;
};
