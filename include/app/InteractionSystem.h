#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "camera.h"
#include "app/Player.h"
#include "app/Interactable.h"

class InteractionSystem {
public:
    bool tryInteract(const Player& player, Camera& camera, const std::vector<Interactable*>& interactables);
    void update(float dt, Camera& camera);
    bool busy() const { 
        return active != nullptr; 
    }
    Interactable* nearby(const Player& player, const std::vector<Interactable*>& interactables) const;
    void cancel();

private:
    enum class Phase { Idle, FlyIn, Playing, FlyOut };
    Interactable* active = nullptr;
    Phase phase = Phase::Idle;
    float phaseTime = 0.0;
    glm::vec3 focusPos{0.0}, focusTarget{0.0};
};
