#pragma once
#include <glm/glm.hpp>

// Axis-aligned box. Scenes use it for walkArea (x/z clamp) and roomBox (view framing).
struct AABB {
    glm::vec3 min{0.0f}, max{0.0f};

    glm::vec3 center() const { return (min + max) * 0.5f; }
    glm::vec3 size() const { return max - min; }
    bool containsXZ(const glm::vec3& p) const {
        return p.x >= min.x && p.x <= max.x && p.z >= min.z && p.z <= max.z;
    }
};
