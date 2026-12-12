#pragma once
#include <vector>
#include <glm/glm.hpp>

class Shader;

struct DirLight {
    glm::vec3 direction{-0.3, -1.0, -0.2};
    glm::vec3 color{0.7, 0.8, 1.0};
    float intensity = 0.45;
};

struct PointLight {
    glm::vec3 position{0.0};
    glm::vec3 color{1.0, 0.75, 0.45};
    float intensity = 1.0;
    float range = 8.0;
    float fadePeriod = 4.0;
    float minimumBrightness = 0.8;
};

struct SpotLight {
    glm::vec3 position{0.0};
    glm::vec3 direction{0.0, 0.0, -1.0};
    glm::vec3 color{1.0, 0.97, 0.9};
    float intensity = 2.2;
    float innerDeg = 15.0;
    float outerDeg = 24.0;
};

struct LightSetup {
    float ambient = 0.10;
    DirLight dir;
    std::vector<PointLight> points;
    SpotLight spot;

    void update(float dt);
    void upload(const Shader& lit) const;
    void cycleSpotIntensity();

    void setDim(float factor);
    void setTint(glm::vec3 color);
    void setFlicker(float rate);

private:
    float time = 0.0;
    int spotLevel = 0;
    float dim = 1.0;
    glm::vec3 tint{1.0};
    float flickerRate = 0.0;

    float pointFlicker(int index) const;
    float spotFlicker() const;
};
