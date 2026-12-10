#pragma once

#include <cmath>
#include <glm/gtc/constants.hpp>
#include "app/Interactable.h"

class PortalInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float pulse = 0.5f + 0.5f * std::sin(t * 5.0f);
        emissive = glm::vec3(0.35f, 0.08f, 0.01f) * pulse;
    }
};

class VecnaInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float phase = glm::two_pi<float>() * t / duration;
        current.position.y = base.position.y - 0.09f * (1.0f - std::cos(phase));
    }
};

class FanHeadInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float fade = std::sin(glm::pi<float>() * t / duration);
        current.rotationDeg.y = base.rotationDeg.y + 25.0f * fade * std::sin(t * 4.0f);
    }
};

class TVScreenInteraction : public Interactable {
public:
    void animate(float t, float) override {
        const float signal = std::sin(t * 13.0f) > 0.0f ? 1.0f : 0.12f;
        emissive = glm::vec3(0.28f, 0.40f, 0.55f) * signal;
    }
};