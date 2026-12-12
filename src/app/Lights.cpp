#include "app/Lights.h"
#include "shader.h"

#include <algorithm>
#include <cmath>
#include <string>

static const float presetScale[4] = {1.0, 0.45, 1.65, 0.85};
static const glm::vec3 presetTint[4] = {
    {1.0, 1.0, 1.0},
    {1.0, 0.78, 0.55},
    {1.0, 0.98, 0.95},
    {0.65, 0.82, 1.15}
};

void LightSetup::update(float dt) {
    time += dt;
}

void LightSetup::cycleIntensity() {
    preset = (preset + 1) % 4;
}

void LightSetup::setDim(float factor) {
    dim = std::max<float>(factor, 0.0);
}

void LightSetup::setTint(glm::vec3 color) {
    tint = color;
}

void LightSetup::setFlicker(float rate) {
    flickerRate = std::max<float>(rate, 0.0);
}

float LightSetup::pointFlicker(int index) const {
    float offset = index * 1.7;
    if (flickerRate <= 0.0) {
        return 0.90 + 0.07 * sin(5.3 * time + offset) + 0.03 * sin(13.7 * time + offset);
    }
    float wave = 0.5 + 0.3 * sin(time * flickerRate * 2.0 + offset)
                      + 0.2 * sin(time * flickerRate * 5.3 + offset * 2.0);
    return 0.25 + 0.90 * wave;
}

float LightSetup::spotFlicker() const {
    if (flickerRate <= 0.0) return 1.0;
    float wave = sin(time * flickerRate * 2.3) + sin(time * flickerRate * 6.1);
    return wave < -1.1 ? 0.15 : 1.0;
}

void LightSetup::upload(const Shader& lit) const {
    constexpr float SPECULAR_SCALE = 0.35;
    glm::vec3 scale = presetTint[preset] * tint * (presetScale[preset] * dim);

    lit.setFloat("shininess", 32.0);

    glm::vec3 dirDiffuse = dir.color * dir.intensity * scale;
    lit.setVec3("dirLight.direction", dir.direction);
    lit.setVec3("dirLight.ambient", glm::vec3(ambient) * scale);
    lit.setVec3("dirLight.diffuse", dirDiffuse);
    lit.setVec3("dirLight.specular", dirDiffuse * SPECULAR_SCALE);

    int n = std::min((int)points.size(), 4);
    lit.setInt("numPointLights", n);
    for (int i = 0; i < n; i++) {
        const PointLight& pl = points[i];
        std::string base = "pointLights[" + std::to_string(i) + "].";
        glm::vec3 diff = pl.color * pl.intensity * scale * pointFlicker(i);
        float r = std::max<float>(pl.range, 0.1);

        lit.setVec3(base + "position", pl.position);
        lit.setVec3(base + "ambient", glm::vec3(0.0));
        lit.setVec3(base + "diffuse", diff);
        lit.setVec3(base + "specular", diff * SPECULAR_SCALE);
        lit.setFloat(base + "constant", 1.0);
        lit.setFloat(base + "linear", 0.7 / r);
        lit.setFloat(base + "quadratic", 1.8 / (r * r));
    }

    glm::vec3 spotDiffuse = spot.color * spot.intensity * scale * spotFlicker();
    lit.setVec3("spotLight.position", spot.position);
    lit.setVec3("spotLight.direction", spot.direction);
    lit.setVec3("spotLight.ambient", glm::vec3(0.0));
    lit.setVec3("spotLight.diffuse", spotDiffuse);
    lit.setVec3("spotLight.specular", spotDiffuse * SPECULAR_SCALE);
    lit.setFloat("spotLight.constant", 1.0);
    lit.setFloat("spotLight.linear", 0.09);
    lit.setFloat("spotLight.quadratic", 0.032);
    lit.setFloat("spotLight.cutOff", glm::cos(glm::radians(spot.innerDeg)));
    lit.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(spot.outerDeg)));
}
