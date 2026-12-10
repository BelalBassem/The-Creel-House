#pragma once
#include <cmath>
#include "app/Interactable.h"

class RockingChair : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float fade = sin((t / duration) * 3.14159f);
        current.rotationDeg.x = base.rotationDeg.x + 22.0f * fade * sin(t * 7.0f);
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        current.rotationDeg.x = base.rotationDeg.x + 12.0f * sin(idleTime * 2.5f);
    }
    void reset() override { Interactable::reset(); idleTime = 0.0f; interacting = false; }
private:
    float idleTime = 0.0f;
    bool interacting = false;
};

class GrandfatherClock : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float k = sin((t / duration) * 3.14159f);
        float shake = 0.05f * sin(t * 28.0f);
        current.position = base.position + glm::vec3(shake, 0.12f * k, 0.55f * k);
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        current.position.x = base.position.x + 0.03f * sin(idleTime * 18.0f);
        current.position.y = base.position.y + 0.08f * (0.5f + 0.5f * sin(idleTime * 2.0f));
    }
    void reset() override { Interactable::reset(); idleTime = 0.0f; interacting = false; }
private:
    float idleTime = 0.0f;
    bool interacting = false;
};

class GothicStatue : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float k = sin((t / duration) * 3.14159f);
        float pulse = 1.0f + 0.45f * k + 0.06f * k * sin(t * 14.0f);
        current.scale = base.scale * pulse;
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        float breath = 1.0f + 0.16f * sin(idleTime * 2.2f);
        current.scale = base.scale * breath;
    }
    void reset() override { Interactable::reset(); idleTime = 0.0f; interacting = false; }
private:
    float idleTime = 0.0f;
    bool interacting = false;
};

class BloodPortrait : public Interactable {
public:
    void animate(float t, float) override {
        interacting = true;
        float k = sin((t / duration) * 3.14159f);
        tint = glm::mix(glm::vec3(1.0f), glm::vec3(1.0f, 0.15f, 0.15f), k);
        emissive = glm::vec3(0.55f, 0.03f, 0.03f) * k;
    }
    void horrorIdle(float dt) override {
        if (interacting) { interacting = false; return; }
        idleTime += dt;
        float glow = 0.5f + 0.5f * sin(idleTime * 4.0f);
        tint = glm::vec3(1.0f, 0.25f, 0.25f);
        emissive = glm::vec3(0.45f, 0.02f, 0.02f) * glow;
    }
    void reset() override { Interactable::reset(); idleTime = 0.0f; interacting = false; }
private:
    float idleTime = 0.0f;
    bool interacting = false;
};
