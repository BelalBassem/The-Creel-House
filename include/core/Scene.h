#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "core/AABB.h"
#include "core/GameContext.h"
#include "core/bridge/Lights.h"   // Mazen's LightSetup (or a stand-in until it's pushed)

class Shader;
class Interactable;

// Base class for a room. ParlorScene (Mazen) and NurseryScene (Belal) derive from it.
class Scene {
public:
    virtual ~Scene() = default;
    virtual const char* name() const = 0;
    virtual void load() = 0;                                   // load models once
    virtual void update(float dt, GameContext& ctx) = 0;       // animations + horror logic
    virtual void draw(const Shader& lit) = 0;                  // draw every model
    virtual void setHorror(bool on, GameContext& ctx) = 0;     // H pressed: start/stop effect
    virtual void onEnter(GameContext& /*ctx*/) {}                  // scene switched to
    virtual void onExit(GameContext& /*ctx*/)  {}                  // scene switched away from

    AABB walkArea;                         // player can't leave this (x/z)
    AABB roomBox;                          // whole room, used to frame Top/Front/Side views
    glm::vec3 spawnPos{0};  float spawnYawDeg = 0;
    LightSetup lights;                     // Mazen's type
    std::vector<Interactable*> interactables;  // exactly the 4 interactive objects
};
