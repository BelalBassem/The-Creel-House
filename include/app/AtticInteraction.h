#pragma once

#include <cmath>
#include <glm/gtc/constants.hpp>
#include "app/Interactable.h"

class PortalInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float amount = 0.5 + 0.5 * std::sin(t * 5.0);
        glow = glm::vec3(0.35, 0.08, 0.01) * amount;
    }
};

class VecnaInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float amount = 1.0 - std::cos(glm::two_pi<float>() * t / duration);
        current.position.y = base.position.y - 0.09 * amount;
    }
};

class FanHeadInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float amount = std::sin(glm::pi<float>() * t / duration) * std::sin(t * 4.0);
        current.rotationDeg.y = base.rotationDeg.y + 25.0 * amount;
    }
};

class WalkieTalkieInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float amount = t / duration;
        current.rotationDeg.y = base.rotationDeg.y + 360.0 * amount;
        const float vibration = std::sin(glm::pi<float>() * t / duration) * std::sin(glm::two_pi<float>() * 9.0 * t);
        current.position.z = base.position.z + 0.014 * vibration;
    }
};
