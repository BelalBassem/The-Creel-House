#include "app/Lights.h"
#include "shader.h"

#include <algorithm>
#include <cmath>
#include <string>

static const float presetScale[4] = {1.0f, 0.45f, 1.65f, 0.85f};
static const glm::vec3 presetTint[4] = {
    {1.0f, 1.0f, 1.0f},
    {1.0f, 0.78f, 0.55f},
    {1.0f, 0.98f, 0.95f},
    {0.65f, 0.82f, 1.15f}
};

void LightSetup::update(float dt) {
    time += dt;
}

void LightSetup::cycleIntensity() {
    preset = (preset + 1) % 4;
}

void LightSetup::setDim(float factor) {
    dim = std::max(factor, 0.0f);
}

void LightSetup::setTint(glm::vec3 color) {
    tint = color;
}

void LightSetup::setFlicker(float rate) {
    flickerRate = std::max(rate, 0.0f);
}

float LightSetup::pointFlicker(int index) const {
    float offset = index * 1.7f;
    if (flickerRate <= 0.0f) {
        return 0.90f + 0.07f * sin(5.3f * time + offset) + 0.03f * sin(13.7f * time + offset);
    }
    float wave = 0.5f + 0.3f * sin(time * flickerRate * 2.0f + offset)
                      + 0.2f * sin(time * flickerRate * 5.3f + offset * 2.0f);
    return 0.25f + 0.90f * wave;
}

float LightSetup::spotFlicker() const {
    if (flickerRate <= 0.0f) return 1.0f;
    float wave = sin(time * flickerRate * 2.3f) + sin(time * flickerRate * 6.1f);
    return wave < -1.1f ? 0.15f : 1.0f;
}

void LightSetup::upload(const Shader& lit) const {
    glm::vec3 scale = presetTint[preset] * tint * (presetScale[preset] * dim);

    lit.setFloat("shininess", 32.0f);

    glm::vec3 dirDiffuse = dir.color * dir.intensity * scale;
    lit.setVec3("dirLight.direction", dir.direction);
    lit.setVec3("dirLight.ambient", glm::vec3(ambient) * scale);
    lit.setVec3("dirLight.diffuse", dirDiffuse);
    lit.setVec3("dirLight.specular", dirDiffuse * 0.35f);

    int n = std::min((int)points.size(), 4);
    lit.setInt("numPointLights", n);
    for (int i = 0; i < n; i++) {
        const PointLight& pl = points[i];
        std::string base = "pointLights[" + std::to_string(i) + "].";
        glm::vec3 diff = pl.color * pl.intensity * scale * pointFlicker(i);
        float r = std::max(pl.range, 0.1f);

        lit.setVec3(base + "position", pl.position);
        lit.setVec3(base + "ambient", glm::vec3(0.0f));
        lit.setVec3(base + "diffuse", diff);
        lit.setVec3(base + "specular", diff * 0.35f);
        lit.setFloat(base + "constant", 1.0f);
        lit.setFloat(base + "linear", 0.7f / r);
        lit.setFloat(base + "quadratic", 1.8f / (r * r));
    }

    glm::vec3 spotDiffuse = spot.color * spot.intensity * scale * spotFlicker();
    lit.setVec3("spotLight.position", spot.position);
    lit.setVec3("spotLight.direction", spot.direction);
    lit.setVec3("spotLight.ambient", glm::vec3(0.0f));
    lit.setVec3("spotLight.diffuse", spotDiffuse);
    lit.setVec3("spotLight.specular", spotDiffuse * 0.35f);
    lit.setFloat("spotLight.constant", 1.0f);
    lit.setFloat("spotLight.linear", 0.09f);
    lit.setFloat("spotLight.quadratic", 0.032f);
    lit.setFloat("spotLight.cutOff", glm::cos(glm::radians(spot.innerDeg)));
    lit.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(spot.outerDeg)));
}
