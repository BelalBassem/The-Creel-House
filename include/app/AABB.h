#pragma once
#include <glm/glm.hpp>

struct AABB {
    glm::vec3 min = {0.0 , 0.0 , 0.0};
    glm::vec3 max = {0.0 ,0.0 , 0.0};
    glm::vec3 center(){ 
        return (min + max) * float{0.5}; 
    }
    glm::vec3 size(){ 
        return max - min;
    }
};
