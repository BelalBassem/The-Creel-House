#pragma once
// Lights.h - Mazen. Shared lighting system (README 5.5). Used by every scene.
#include <vector>
#include <glm/glm.hpp>

class Shader;

struct DirLight {
    glm::vec3 direction{-0.3f, -1.0f, -0.2f};
    glm::vec3 color{0.7f, 0.8f, 1.0f};
    float intensity = 0.45f;
};

struct PointLight {
    glm::vec3 position{0.0f};
    glm::vec3 color{1.0f, 0.75f, 0.45f};
    float intensity = 1.0f;
    float range = 8.0f;
};

struct SpotLight {
    glm::vec3 position{0.0f};
    glm::vec3 direction{0.0f, 0.0f, -1.0f};
    glm::vec3 color{1.0f, 0.97f, 0.9f};
    float intensity = 2.2f;
    float innerDeg = 15.0f;
    float outerDeg = 24.0f;
};

struct LightSetup {
    static constexpr int kMaxPointLights = 4;   // must match MAX_POINT_LIGHTS in lit.frag

    float ambient = 0.10f;
    DirLight dir;
    std::vector<PointLight> points;
    SpotLight spot;

    void update(float dt);                  // advances light animation time
    void upload(const Shader& lit) const;   // sends everything to lit.frag
    void cycleIntensity();                  // L key: next lighting preset

    // Horror / effect tools (all reversible: setDim(1), setTint(vec3(1)), setFlicker(0))
    void setDim(float factor);              // 1 = normal, <1 darker
    void setTint(glm::vec3 color);          // multiplies all light colors, (1,1,1) = none
    void setFlicker(float rate);            // 0 = gentle automatic flicker, >0 = erratic horror flicker

    const char* presetName() const;

private:
    float m_time = 0.0f;
    int m_preset = 0;
    float m_dim = 1.0f;
    glm::vec3 m_tint{1.0f};
    float m_flickerRate = 0.0f;

    float pointFlicker(int index) const;
    float spotFlicker() const;
};
