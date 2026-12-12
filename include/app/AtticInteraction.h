#pragma once

#include <cmath>
#include <glm/gtc/constants.hpp>
#include "app/Interactable.h"

class PortalInteraction : public Interactable {
public:
    void animate(float t) override {
        const glm::vec3 amount = glm::vec3(0.4, 0.1, 0.0) * (0.5f * std::sin(t * 5.0f) + 0.5f);
        glow = amount;
    }
};

class VecnaInteraction : public Interactable {
public:
    void animate(float t) override {
        const float amount = 0.1 * (1.0 - std::cos(glm::two_pi<float>() * t / duration));
        current.position.y = base.position.y - amount;
    }
};

class FanHeadInteraction : public Interactable {
public:
    void animate(float t) override {
        const float amount = 25.0 * std::sin(t * 4.0);
        current.rotationDeg.y = base.rotationDeg.y + amount;
    }
};

class WalkieTalkieInteraction : public Interactable {
public:
    void animate(float t) override {
        const float amount = 360.0 * (t / duration);
        current.rotationDeg.y = base.rotationDeg.y + amount;
        const float vibration = 0.1 * std::sin(t * 50.0);
        current.position.z = base.position.z + vibration;
    }
};
