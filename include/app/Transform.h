#pragma once
#include <glm/glm.hpp>
#include "app/AABB.h"

struct Transform {
    glm::vec3 position{0.0 , 0.0 ,0.0};
    glm::vec3 rotationDeg{0.0, 0.0 ,0.0};
    glm::vec3 scale{1.0 , 1.0 , 1.0};
    glm::mat4 matrix() const;
};
