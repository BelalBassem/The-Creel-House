#pragma once
#include <glm/glm.hpp>
#include "app/AABB.h"

struct Transform {
    glm::vec3 position{0.0f}, rotationDeg{0.0f}, scale{1.0f};

    glm::mat4 matrix() const;
};
