#include "app/InteractionSystem.h"
#include <algorithm>
#include <cmath>

namespace {
const float FLY_TIME   = 0.8f;
const float AUTO_DIST  = 1.5f;
const float AUTO_RAISE = 0.4f;

float smooth(float x) {
    x = glm::clamp(x, 0.0f, 1.0f);
    return x * x * (3.0f - 2.0f * x);
}
}
Interactable* InteractionSystem::nearby(const Player& player, const Scene& scene) const {
    glm::vec3 eye  = player.eyePosition();
    glm::vec3 look = player.front();
    Interactable* best = nullptr;
    float bestDist = 1e9f;

    for (Interactable* obj : scene.interactables) {
        glm::vec3 toObj = obj->center() - eye;
        float dist = glm::length(glm::vec3(toObj.x, 0.0f, toObj.z));
        if (dist > obj->range) continue;

        float cosAngle = glm::dot(glm::normalize(toObj), look);
        if (cosAngle < std::cos(glm::radians(obj->maxAngleDeg))) continue;

        if (dist < bestDist) { best = obj; bestDist = dist; }
    }
    return best;
}
bool InteractionSystem::tryInteract(const Player& player, Camera&, Scene& scene) {
    if (busy()) return false;
    Interactable* target = nearby(player, scene);
    if (!target) return false;

    m_focusPos    = target->focusCamPos;
    m_focusTarget = target->focusCamTarget;
    if (glm::length(m_focusTarget - m_focusPos) < 0.01f) {
        m_focusTarget = target->center();
        glm::vec3 back = player.eyePosition() - m_focusTarget;
        back.y = 0.0f;
        if (glm::length(back) < 0.01f) back = -player.flatFront();
        m_focusPos = m_focusTarget + glm::normalize(back) * AUTO_DIST + glm::vec3(0.0f, AUTO_RAISE, 0.0f);
    }

    m_active = target;
    m_phase = Phase::FlyIn;
    m_t = 0.0f;
    return true;
}
void InteractionSystem::update(float dt, Camera& camera) {
    if (!m_active) return;
    m_t += dt;

    glm::vec3 navPos    = camera.position();
    glm::vec3 navTarget = navPos + camera.front();

    if (m_phase == Phase::FlyIn) {
        float s = smooth(m_t / FLY_TIME);
        camera.setPose(glm::mix(navPos, m_focusPos, s), glm::mix(navTarget, m_focusTarget, s));
        if (m_t >= FLY_TIME) { m_phase = Phase::Playing; m_t = 0.0f; }
    }
    else if (m_phase == Phase::Playing) {
        camera.setPose(m_focusPos, m_focusTarget);
        m_active->animate(std::min(m_t, m_active->duration), dt);
        if (m_t >= m_active->duration) {
            m_active->reset();
            m_phase = Phase::FlyOut; m_t = 0.0f;
        }
    }
    else if (m_phase == Phase::FlyOut) {
        float s = smooth(m_t / FLY_TIME);
        camera.setPose(glm::mix(m_focusPos, navPos, s), glm::mix(m_focusTarget, navTarget, s));
        if (m_t >= FLY_TIME) { m_active = nullptr; m_phase = Phase::Idle; }
    }
}
void InteractionSystem::cancel() {
    if (m_active) m_active->reset();
    m_active = nullptr;
    m_phase = Phase::Idle;
}
