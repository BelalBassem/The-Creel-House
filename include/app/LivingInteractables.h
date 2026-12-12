#pragma once
#include <cmath>
#include "app/Interactable.h"

class RockingChair : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float fade = sin((t / duration) * 3.14159);
        current.rotationDeg.x = base.rotationDeg.x + 22.0 * fade * sin(t * 7.0);
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        current.rotationDeg.x = base.rotationDeg.x + 12.0 * sin(idleTime * 2.5);
    }
    void reset() override { Interactable::reset(); idleTime = 0.0; interacting = false; }
private:
    float idleTime = 0.0;
    bool interacting = false;
};

class GrandfatherClock : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float k = sin((t / duration) * 3.14159);
        float shake = 0.05 * sin(t * 28.0);
        current.position = base.position + glm::vec3(shake, 0.12 * k, 0.55 * k);
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        current.position.x = base.position.x + 0.03 * sin(idleTime * 18.0);
        current.position.y = base.position.y + 0.08 * (0.5 + 0.5 * sin(idleTime * 2.0));
    }
    void reset() override { Interactable::reset(); idleTime = 0.0; interacting = false; }
private:
    float idleTime = 0.0;
    bool interacting = false;
};

class GothicStatue : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float k = sin((t / duration) * 3.14159);
        float pulse = 1.0 + 0.45 * k + 0.06 * k * sin(t * 14.0);
        current.scale = base.scale * pulse;
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        float breath = 1.0 + 0.16 * sin(idleTime * 2.2);
        current.scale = base.scale * breath;
    }
    void reset() override { Interactable::reset(); idleTime = 0.0; interacting = false; }
private:
    float idleTime = 0.0;
    bool interacting = false;
};

class BloodPortrait : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float k = sin((t / duration) * 3.14159);
        scale = glm::mix(glm::vec3(1.0), glm::vec3(1.0, 0.15, 0.15), k);
        glow = glm::vec3(0.55, 0.03, 0.03) * k;
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        float glowAmount = 0.5 + 0.5 * sin(idleTime * 4.0);
        scale = glm::vec3(1.0, 0.25, 0.25);
        glow = glm::vec3(0.45, 0.02, 0.02) * glowAmount;
    }
    void reset() override { Interactable::reset(); idleTime = 0.0; interacting = false; }
private:
    float idleTime = 0.0;
    bool interacting = false;
};
