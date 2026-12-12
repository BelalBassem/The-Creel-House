#pragma once
#include <cmath>
#include <glm/gtc/constants.hpp>
#include "app/Interactable.h"

class RockingChair : public Interactable {
public:
    void animate(float t) override {
        interacting = true;
        current.rotationDeg.x = base.rotationDeg.x + 20.0 * sin(t * 7.0);
    }
    void horrorIdle(float dt) override {
        if (interacting) { 
            interacting = false; 
            return; 
        }
        idleTime += dt;
        current.rotationDeg.x = base.rotationDeg.x + 12.0 * sin(idleTime * 2.5);
    }
    void reset() override {
         Interactable::reset(); 
         idleTime = 0.0; 
         interacting = false;
     }

private:
    float idleTime = 0.0;
    bool interacting = false;
};

class GrandfatherClock : public Interactable {
public:
    void animate(float t) override {
        interacting = true;
        float k = sin((t / duration) * glm::pi<float>());
        float shake = 0.1 * sin(t * 30.0);
        current.position = base.position + glm::vec3(shake, 0.1 * k, 0.5 * k);
    }
    void horrorIdle(float dt) override {
        if (interacting) { 
            interacting = false; 
            return; 
        }
        idleTime += dt;
        current.position.x = base.position.x + 0.1 * sin(idleTime * 18.0);
        current.position.y = base.position.y + 0.1 * (0.5 + 0.5 * sin(idleTime * 2.0));
    }
    void reset() override { 
        Interactable::reset(); 
        idleTime = 0.0; 
        interacting = false; 
    }

private:
    float idleTime = 0.0;
    bool interacting = false;
};

class GothicStatue : public Interactable {
public:
    void animate(float t) override {
        interacting = true;
        float pulse = 1.0 + 0.5 * sin((t / duration) * glm::pi<float>());
        current.scale = base.scale * pulse;
    }
    void horrorIdle(float dt) override {
        if (interacting) {
            interacting = false;
            return;
        }
        idleTime += dt;
        float breath = 1.0 + 0.2 * sin(idleTime * 2.0);
        current.scale = base.scale * breath;
    }
    void reset() override { Interactable::reset(); idleTime = 0.0; interacting = false; }
private:
    float idleTime = 0.0;
    bool interacting = false;
};

class BloodPortrait : public Interactable {
public:
    void animate(float t) override {
        interacting = true;
        float k = sin((t / duration) * glm::pi<float>());
        scale = glm::mix(glm::vec3(1.0), glm::vec3(1.0, 0.2, 0.2), k);
        glow = glm::vec3(0.5, 0.1, 0.1) * k;
    }
    void horrorIdle(float dt) override {
        if (interacting) { 
            interacting = false; 
            return; 
        }
        idleTime += dt;
        float glowAmount = 0.5 + 0.5 * sin(idleTime * 4.0);
        scale = glm::vec3(1.0, 0.2, 0.2);
        glow = glm::vec3(0.5, 0.1, 0.1) * glowAmount;
    }
    void reset() override { 
        Interactable::reset(); 
        idleTime = 0.0; 
        interacting = false; 
    }

private:
    float idleTime = 0.0;
    bool interacting = false;
};
