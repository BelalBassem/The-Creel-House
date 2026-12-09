#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "app/AABB.h"
#include "app/GameContext.h"
#include "app/bridge/Lights.h"

class Shader;
class Interactable;

class Scene {
public:
    virtual ~Scene() = default;
    virtual const char* name() const = 0;
    virtual void load() = 0;
    virtual void update(float dt, GameContext& ctx) = 0;
    virtual void draw(const Shader& lit) = 0;
    virtual void setHorror(bool on, GameContext& ctx) = 0;
    virtual void onEnter(GameContext&) {}
    virtual void onExit(GameContext&)  {}

    AABB walkArea;
    AABB roomBox;
    glm::vec3 spawnPos{0};  float spawnYawDeg = 0;
    LightSetup lights;
    std::vector<Interactable*> interactables;
};
