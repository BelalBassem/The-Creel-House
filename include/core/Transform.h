#pragma once
#include <glm/glm.hpp>
#include "core/AABB.h"

// Position / rotation (degrees, per axis) / scale of one placed object.
struct Transform {
    glm::vec3 position{0.0f}, rotationDeg{0.0f}, scale{1.0f};

    glm::mat4 matrix() const;   // T * Ry * Rx * Rz * S
};
