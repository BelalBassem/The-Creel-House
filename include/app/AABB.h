#pragma once
#include <glm/glm.hpp>

struct AABB {
    glm::vec3 min{0.0f}, max{0.0f};

    glm::vec3 center() const { return (min + max) * 0.5f; }
    glm::vec3 size() const { return max - min; }
};
