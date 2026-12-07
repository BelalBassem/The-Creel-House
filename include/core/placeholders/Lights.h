#pragma once
// STAND-IN for Mazen's lighting/Lights.h (README §5.5). Used only until that file exists.
// It stores values but does nothing: the basic shader ignores lights.
#include <vector>
#include <glm/glm.hpp>

class Shader;

struct DirLight   { glm::vec3 direction{-0.3f, -1.0f, -0.2f}, color{1.0f}; float intensity = 0.3f; };
struct PointLight { glm::vec3 position{0.0f}, color{1.0f}; float intensity = 1.0f, range = 5.0f; };
struct SpotLight  { glm::vec3 position{0.0f}, direction{0.0f, 0.0f, -1.0f}, color{1.0f};
                    float intensity = 1.0f, innerDeg = 12.0f, outerDeg = 20.0f; };

struct LightSetup {
    float ambient = 0.05f;
    DirLight dir;
    std::vector<PointLight> points;
    SpotLight spot;

    void update(float) {}
    void upload(const Shader&) const {}
    void cycleIntensity() {}

    void setDim(float) {}
    void setTint(glm::vec3) {}
    void setFlicker(float) {}
};
