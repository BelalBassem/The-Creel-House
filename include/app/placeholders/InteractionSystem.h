#pragma once
#include <cmath>
#include <glm/glm.hpp>
#include "app/Scene.h"
#include "app/bridge/Camera.h"
#include "app/bridge/Player.h"
#include "app/bridge/Interactable.h"

class InteractionSystem {
public:
    bool tryInteract(const Player& p, Camera&, Scene& s) {
        if (busy()) return false;
        m_active = nearby(p, s);
        m_t = 0.0f;
        return m_active != nullptr;
    }

    void update(float dt, Camera&) {
        if (!m_active) return;
        m_t += dt;
        if (m_t < m_active->duration) { m_active->animate(m_t, dt); return; }
        m_active->reset();
        m_active = nullptr;
    }

    bool busy() const { return m_active != nullptr; }

    Interactable* nearby(const Player& p, const Scene& s) const {
        const float y = glm::radians(p.yawDeg), x = glm::radians(p.pitchDeg);
        const glm::vec3 look(std::cos(x) * std::sin(y), std::sin(x), -std::cos(x) * std::cos(y));
        const glm::vec3 eye = p.position + glm::vec3(0.0f, 1.7f, 0.0f);
        Interactable* best = nullptr;
        float bestDist = 1e9f;
        for (Interactable* it : s.interactables) {
            glm::vec3 to = it->current.position - p.position;
            to.y = 0.0f;
            const float dist = glm::length(to);
            if (dist > it->range || dist >= bestDist) continue;
            const glm::vec3 dir = glm::normalize(it->current.position - eye);
            const float angle = glm::degrees(std::acos(glm::clamp(glm::dot(dir, look), -1.0f, 1.0f)));
            if (angle > it->maxAngleDeg) continue;
            best = it; bestDist = dist;
        }
        return best;
    }

private:
    Interactable* m_active = nullptr;
    float m_t = 0.0f;
};
