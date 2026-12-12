#pragma once
#include <glm/glm.hpp>
#include "app/AABB.h"

struct Transform {
    glm::vec3 position{0.0}, rotationDeg{0.0}, scale{1.0};

    glm::mat4 matrix() const;
};
