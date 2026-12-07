#pragma once
// STAND-IN for Azar's player/Interactable.h (README §5.4). Used only until that file exists.
// Identical to the README definition.
#include <string>
#include <glm/glm.hpp>
#include "core/Model.h"
#include "core/Transform.h"

class Shader;

class Interactable {
public:
    virtual ~Interactable() = default;
    std::string name;
    Model*     model = nullptr;
    Transform  base;
    Transform  current;
    glm::vec3  tint{1}, emissive{0};
    float      range = 2.0f;
    float      maxAngleDeg = 30.0f;
    glm::vec3  focusCamPos{0}, focusCamTarget{0};
    float      duration = 3.0f;

    virtual void animate(float t, float dt) = 0;
    virtual void reset() { current = base; tint = glm::vec3(1); emissive = glm::vec3(0); }
    virtual void horrorIdle(float /*dt*/) {}
    void draw(const Shader& s) const { model->draw(s, current.matrix(), tint, emissive); }
};
