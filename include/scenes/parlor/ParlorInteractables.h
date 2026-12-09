#pragma once
// ParlorInteractables.h - Mazen.
// Four interactive objects for Scene 1 (The Parlor), one per animation type:
//   1. RockingChair     -> Rotation
//   2. GrandfatherClock -> Translation
//   3. GothicStatue     -> Scaling
//   4. BloodPortrait    -> Color + Emissive
#include <cmath>
#include "app/bridge/Interactable.h"

// Small shared helper so horrorIdle() does not overwrite an active E interaction
class ParlorItem : public Interactable {
public:
    void reset() override { Interactable::reset(); m_idleTime = 0.0f; m_animating = false; }
protected:
    bool skipIdle() {
        if (!m_animating) return false;
        m_animating = false;
        return true;
    }
    float m_idleTime = 0.0f;
    bool  m_animating = false;
};

// 1. ROTATION: rocks back and forth smoothly
class RockingChair : public ParlorItem {
public:
    void animate(float t, float) override {
        m_animating = true;
        float fade = std::sin((t / duration) * 3.14159f);
        current.rotationDeg.x = base.rotationDeg.x + 22.0f * fade * std::sin(t * 7.0f);
    }
    void horrorIdle(float dt) override {
        if (skipIdle()) return;
        m_idleTime += dt;
        current.rotationDeg.x = base.rotationDeg.x + 12.0f * std::sin(m_idleTime * 2.5f);
    }
};

// 2. TRANSLATION: lurches forward and shudders, then returns
class GrandfatherClock : public ParlorItem {
public:
    void animate(float t, float) override {
        m_animating = true;
        float k = std::sin((t / duration) * 3.14159f);
        float shake = 0.05f * std::sin(t * 28.0f);
        current.position = base.position + glm::vec3(shake, 0.12f * k, 0.55f * k);
    }
    void horrorIdle(float dt) override {
        if (skipIdle()) return;
        m_idleTime += dt;
        current.position.x = base.position.x + 0.03f * std::sin(m_idleTime * 18.0f);
        current.position.y = base.position.y + 0.08f * (0.5f + 0.5f * std::sin(m_idleTime * 2.0f));
    }
};

// 3. SCALING: eerily swells larger and warps, then returns to normal size
class GothicStatue : public ParlorItem {
public:
    void animate(float t, float) override {
        m_animating = true;
        float k = std::sin((t / duration) * 3.14159f);
        float pulse = 1.0f + 0.45f * k + 0.06f * k * std::sin(t * 14.0f);
        current.scale = base.scale * pulse;
    }
    void horrorIdle(float dt) override {
        if (skipIdle()) return;
        m_idleTime += dt;
        float breath = 1.0f + 0.16f * std::sin(m_idleTime * 2.2f);
        current.scale = base.scale * breath;
    }
};

// 4. COLOR + EMISSIVE: turns crimson and glows in the dark
class BloodPortrait : public ParlorItem {
public:
    void animate(float t, float) override {
        m_animating = true;
        float k = std::sin((t / duration) * 3.14159f);
        tint = glm::mix(glm::vec3(1.0f), glm::vec3(1.0f, 0.15f, 0.15f), k);
        emissive = glm::vec3(0.55f, 0.03f, 0.03f) * k;
    }
    void horrorIdle(float dt) override {
        if (skipIdle()) return;
        m_idleTime += dt;
        float glow = 0.5f + 0.5f * std::sin(m_idleTime * 4.0f);
        tint = glm::vec3(1.0f, 0.25f, 0.25f);
        emissive = glm::vec3(0.45f, 0.02f, 0.02f) * glow;
    }
};
