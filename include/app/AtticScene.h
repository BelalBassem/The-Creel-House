#pragma once
#include "app/Scene.h"

class AtticScene : public Scene {
public:
    const char* name() const override { return "The Attic"; }
    void load() override;
    void update(float dt, GameContext& ctx) override;
    void draw(const Shader& lit) override;
    void setHorror(bool on, GameContext& ctx) override;
};
