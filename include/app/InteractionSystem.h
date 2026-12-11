#pragma once
#include <glm/glm.hpp>
#include "app/Scene.h"
#include "camera.h"
#include "app/Player.h"
#include "app/Interactable.h"

class InteractionSystem {
public:
    bool tryInteract(const Player& player, Camera& camera, Scene& scene);
    void update(float dt, Camera& camera);
    bool busy() const { return m_active != nullptr; }
    Interactable* nearby(const Player& player, const Scene& scene) const;
    void cancel();

private:
    enum class Phase { Idle, FlyIn, Playing, FlyOut };
    Interactable* m_active = nullptr;
    Phase m_phase = Phase::Idle;
    float m_t = 0.0f;
    glm::vec3 m_focusPos{0.0f}, m_focusTarget{0.0f};
};
