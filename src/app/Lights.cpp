#include "app/Lights.h"
#include "shader.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/constants.hpp>
#include <string>

static const float spotBrightness[3] = {1.0, 1.5, 0.45};

void LightSetup::update(float dt) {
    time += dt;
}

void LightSetup::cycleSpotIntensity() {
    spotLevel++;
    if (spotLevel >= 3) {
        spotLevel = 0;
    }
}

void LightSetup::setDim(float factor) {
    if (factor < 0.0) {
        dim = 0.0;
    } else {
        dim = factor;
    }
}

void LightSetup::setTint(glm::vec3 color) {
    tint = color;
}

void LightSetup::setFlicker(float rate) {
    if (rate < 0.0) {
        flickerRate = 0.0;
    } else {
        flickerRate = rate;
    }
}

float LightSetup::pointFlicker(int index) const {
    if (flickerRate <= 0.0) {
        const PointLight& light = points[index];
        const float x = glm::pi<float>() * time / light.fadePeriod;
        const float amount = 0.5 + 0.5 * cos(2.0 * x);
        return light.minimumBrightness + (1.0 - light.minimumBrightness) * amount;
    }

    const float x = time * flickerRate + index;
    const float wave = 0.5 + 0.3 * sin(2.0 * x) + 0.2 * sin(4.0 * x);
    return 0.25 + 0.90 * wave;
}

float LightSetup::spotFlicker() const {
    if (flickerRate <= 0.0) 
        return 1.0;
    float wave = sin(time * flickerRate * 2.3) + sin(time * flickerRate * 6.1);
    if (wave < -1.1) {
        return 0.15;
    } else {
        return 1.0;
    }
}

void LightSetup::upload(const Shader& lit) const {
    constexpr float SPECULAR_SCALE = 0.35;
    glm::vec3 scale = tint * dim;

    lit.setFloat("shininess", 32.0);

    const float daylight = 0.875 + 0.125 * cos(glm::two_pi<float>() * time / 8.0);
    glm::vec3 dirDiffuse = dir.color * dir.intensity * daylight * scale;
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

    glm::vec3 spotDiffuse = spot.color * spot.intensity * spotBrightness[spotLevel] * scale * spotFlicker();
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
