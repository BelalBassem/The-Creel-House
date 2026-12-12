#include "app/InteractionSystem.h"
#include <algorithm>
#include <cmath>

namespace {
const float FLY_TIME   = 0.8;
const float AUTO_DIST  = 1.5;
const float AUTO_RAISE = 0.4;

float smooth(float x) {
    x = glm::clamp<float>(x, 0.0, 1.0);
    return x * x * (3.0 - 2.0 * x);
}

}
Interactable* InteractionSystem::nearby(const Player& player, const std::vector<Interactable*>& interactables) const {
    glm::vec3 eye  = player.eyePosition();
    glm::vec3 look = player.front();
    Interactable* best = nullptr;
    float bestDist = 1e9;

    for (Interactable* obj : interactables) {
        glm::vec3 toObj = obj->center() - eye;
        float dist = glm::length(glm::vec3(toObj.x, 0.0, toObj.z));
        if (dist > obj->range) 
            continue;

        float cosAngle = glm::dot(glm::normalize(toObj), look);
        if (cosAngle < std::cos(glm::radians(obj->maxAngleDegree))) 
            continue;

        if (dist < bestDist) { 
            best = obj; 
            bestDist = dist; 
        }
    }
    return best;
}
bool InteractionSystem::tryInteract(const Player& player, Camera&, const std::vector<Interactable*>& interactables) {
    if (busy()) 
        return false;
    Interactable* target = nearby(player, interactables);
    if (!target)
        return false;

    focusPos = target->cameraPosition;
    focusTarget = target->cameraNormal;
    if (glm::length(focusTarget - focusPos) < 0.01) {
        focusTarget = target->center();
        glm::vec3 back = player.eyePosition() - focusTarget;
        back.y = 0.0;
        if (glm::length(back) < 0.01) 
            back = -player.flatFront();
        focusPos = focusTarget + glm::normalize(back) * AUTO_DIST + glm::vec3(0.0, AUTO_RAISE, 0.0);
    }

    active = target;
    phase = Phase::FlyIn;
    phaseTime = 0.0;
    return true;
}
void InteractionSystem::update(float dt, Camera& camera) {
    if (!active) 
        return;
    phaseTime += dt;

    glm::vec3 navPos = camera.position();
    glm::vec3 navTarget = navPos + camera.front();

    if (phase == Phase::FlyIn) {
        float s = smooth(phaseTime / FLY_TIME);
        camera.setPose(glm::mix(navPos, focusPos, s), glm::mix(navTarget, focusTarget, s));
        if (phaseTime >= FLY_TIME) { 
            phase = Phase::Playing; 
            phaseTime = 0.0; 
        }
    }
    else if (phase == Phase::Playing) {
        camera.setPose(focusPos, focusTarget);
        active->animate(std::min(phaseTime, active->duration));
        if (phaseTime >= active->duration) {
            active->reset();
            phase = Phase::FlyOut; phaseTime = 0.0;
        }
    }
    else if (phase == Phase::FlyOut) {
        float s = smooth(phaseTime / FLY_TIME);
        camera.setPose(glm::mix(focusPos, navPos, s), glm::mix(focusTarget, navTarget, s));
        if (phaseTime >= FLY_TIME) { 
            active = nullptr; 
            phase = Phase::Idle; 
        }
    }
}
void InteractionSystem::cancel() {
    if (active) 
        active->reset();
    active = nullptr;
    phase = Phase::Idle;
}
