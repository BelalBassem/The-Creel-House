#include "lighting/Lights.h"
#include "app/Shader.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>

namespace {

struct Preset { const char* name; float scale; glm::vec3 tint; };

// L key cycles through these four looks
const Preset kPresets[4] = {
    {"Haunted Night",        1.00f, {1.00f, 1.00f, 1.00f}},
    {"Dim Candlelight",      0.45f, {1.00f, 0.78f, 0.55f}},
    {"Bright Inspection",    1.65f, {1.00f, 0.98f, 0.95f}},
    {"Eerie Cold Moonlight", 0.85f, {0.65f, 0.82f, 1.15f}},
};

// cheap repeatable pseudo-random number in [0,1) from an integer
float hash01(int n) {
    float s = std::sin(static_cast<float>(n) * 12.9898f + 78.233f) * 43758.5453f;
    return s - std::floor(s);
}

std::string idx(const char* base, int i, const char* field) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%s[%d].%s", base, i, field);
    return buf;
}

glm::vec3 safeNormalize(const glm::vec3& v, const glm::vec3& fallback) {
    return glm::length(v) > 1e-5f ? glm::normalize(v) : fallback;
}

}

void LightSetup::update(float dt) { m_time += dt; }

void LightSetup::cycleIntensity() {
    m_preset = (m_preset + 1) % 4;
    std::cout << "[Lights] preset: " << presetName() << std::endl;
}

const char* LightSetup::presetName() const { return kPresets[m_preset].name; }

void LightSetup::setDim(float factor) { m_dim = std::max(factor, 0.0f); }
void LightSetup::setTint(glm::vec3 color) { m_tint = color; }
void LightSetup::setFlicker(float rate) { m_flickerRate = std::max(rate, 0.0f); }

float LightSetup::pointFlicker(int index) const {
    const float t = m_time, k = static_cast<float>(index);
    if (m_flickerRate <= 0.0f) {
        // always-on gentle flame flicker (automatic light animation)
        return 0.90f + 0.07f * std::sin(5.3f * t + k * 1.7f) + 0.03f * std::sin(13.7f * t + k * 3.1f);
    }
    // horror: jump to a new random brightness 'rate' times per second, smoothed a little
    const float step = t * m_flickerRate + k * 3.7f;
    const int i = static_cast<int>(std::floor(step));
    const float f = step - static_cast<float>(i);
    const float a = hash01(i), b = hash01(i + 1);
    const float n = a + (b - a) * (f * f * (3.0f - 2.0f * f));
    return 0.20f + 0.95f * n;
}

float LightSetup::spotFlicker() const {
    if (m_flickerRate <= 0.0f) return 1.0f;
    // flashlight sputters: mostly on, sometimes cuts out
    const int i = static_cast<int>(std::floor(m_time * m_flickerRate * 1.3f));
    return hash01(i * 7 + 3) < 0.22f ? 0.12f : 1.0f;
}

void LightSetup::upload(const Shader& lit) const {
    const Preset& p = kPresets[m_preset];
    const glm::vec3 k = p.tint * m_tint * (p.scale * m_dim);   // global multiplier for every light

    lit.setVec3("u_AmbientColor", glm::vec3(ambient) * k);
    lit.setFloat("u_Shininess", 32.0f);
    lit.setFloat("u_SpecStrength", 0.35f);

    lit.setVec3("u_DirLight.direction", safeNormalize(dir.direction, glm::vec3(0, -1, 0)));
    lit.setVec3("u_DirLight.color", dir.color * dir.intensity * k);

    if (static_cast<int>(points.size()) > kMaxPointLights) {
        static bool warned = false;
        if (!warned) {
            std::cerr << "[Lights] warning: " << points.size() << " point lights configured, but max is "
                      << kMaxPointLights << " (extras ignored)" << std::endl;
            warned = true;
        }
    }
    const int n = std::min(static_cast<int>(points.size()), kMaxPointLights);
    lit.setInt("u_NumPointLights", n);
    for (int i = 0; i < n; ++i) {
        const PointLight& pl = points[i];
        lit.setVec3(idx("u_PointLights", i, "position").c_str(), pl.position);
        lit.setVec3(idx("u_PointLights", i, "color").c_str(), pl.color * pl.intensity * k * pointFlicker(i));
        lit.setFloat(idx("u_PointLights", i, "range").c_str(), pl.range);
    }

    lit.setInt("u_SpotEnabled", 1);
    lit.setVec3("u_SpotLight.position", spot.position);
    lit.setVec3("u_SpotLight.direction", safeNormalize(spot.direction, glm::vec3(0, 0, -1)));
    lit.setVec3("u_SpotLight.color", spot.color * spot.intensity * k * spotFlicker());
    lit.setFloat("u_SpotLight.cutOff", std::cos(glm::radians(spot.innerDeg)));
    lit.setFloat("u_SpotLight.outerCutOff", std::cos(glm::radians(spot.outerDeg)));
    lit.setFloat("u_SpotLight.range", 25.0f);
}
