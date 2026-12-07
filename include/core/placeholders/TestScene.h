#pragma once
// PLACEHOLDER room, used only while ParlorScene / NurseryScene don't exist yet.
// A floor with a few crates; one crate is interactive (spins and glows on E),
// and H makes all crates glow red. It exercises Model, Transform, SceneManager,
// key dispatch and the HUD before the real scenes land.
#include <cmath>
#include <memory>
#include <string>
#include <vector>
#include "core/Model.h"
#include "core/Scene.h"
#include "core/Shader.h"
#include "core/Transform.h"
#include "core/bridge/Interactable.h"

class TestSpinCrate : public Interactable {
public:
    void animate(float t, float) override {
        const float k = t / duration;
        current.rotationDeg.y = base.rotationDeg.y + 360.0f * k;
        emissive = glm::vec3(0.6f, 0.45f, 0.1f) * std::sin(k * 3.14159f);
    }
    void horrorIdle(float dt) override { current.rotationDeg.y += 20.0f * dt; }
};

class TestScene : public Scene {
public:
    TestScene(std::string name, int variant) : m_name(std::move(name)), m_variant(variant) {}

    const char* name() const override { return m_name.c_str(); }

    void load() override {
        m_floor = std::make_unique<Model>(std::string(ASSET_DIR) + "test/floor/floor.obj");
        m_crate = std::make_unique<Model>(std::string(ASSET_DIR) + "test/crate/crate.obj");

        walkArea = {{-4.5f, 0.0f, -4.5f}, {4.5f, 0.0f, 4.5f}};
        roomBox  = {{-5.0f, 0.0f, -5.0f}, {5.0f, 2.5f, 5.0f}};
        spawnPos = {0.0f, 0.0f, 3.5f};
        spawnYawDeg = 0.0f;

        const float side = m_variant == 0 ? 1.0f : -1.0f;
        for (int i = 0; i < 3; ++i) {
            Transform t;
            t.position = {side * (-3.0f + 1.2f * i), 0.0f, -3.5f + 0.4f * i};
            t.rotationDeg.y = 25.0f * i;
            t.scale = glm::vec3(0.8f + 0.2f * i);
            m_static.push_back(t);
        }

        m_spin.name = "Crate";
        m_spin.model = m_crate.get();
        m_spin.base.position = {side * 1.5f, 0.0f, 0.0f};
        m_spin.base.scale = glm::vec3(0.7f);
        m_spin.current = m_spin.base;
        m_spin.range = 2.5f;
        m_spin.maxAngleDeg = 35.0f;
        interactables = {&m_spin};
    }

    void update(float dt, GameContext& ctx) override {
        if (ctx.horror) m_spin.horrorIdle(dt);
    }

    void draw(const Shader& lit) override {
        const glm::vec3 floorTint = m_variant == 0 ? glm::vec3(1.0f) : glm::vec3(0.75f, 0.85f, 1.15f);
        m_floor->draw(lit, Transform{}.matrix(), floorTint);
        const glm::vec3 glow = m_horror ? glm::vec3(0.35f, 0.0f, 0.0f) : glm::vec3(0.0f);
        for (const Transform& t : m_static) m_crate->draw(lit, t.matrix(), glm::vec3(1.0f), glow);
        m_spin.draw(lit);
    }

    void setHorror(bool on, GameContext&) override {
        m_horror = on;
        if (!on) m_spin.reset();
    }

private:
    std::string m_name;
    int m_variant;
    bool m_horror = false;
    std::unique_ptr<Model> m_floor, m_crate;
    std::vector<Transform> m_static;
    TestSpinCrate m_spin;
};
