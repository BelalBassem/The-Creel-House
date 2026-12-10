#pragma once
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
    float ambient = 0.10f;
    DirLight dir;
    std::vector<PointLight> points;
    SpotLight spot;

    void update(float dt);
    void upload(const Shader& lit) const;
    void cycleIntensity();

    void setDim(float factor);
    void setTint(glm::vec3 color);
    void setFlicker(float rate);

private:
    float time = 0.0f;
    int preset = 0;
    float dim = 1.0f;
    glm::vec3 tint{1.0f};
    float flickerRate = 0.0f;

    float pointFlicker(int index) const;
    float spotFlicker() const;
};
