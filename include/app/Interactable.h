#pragma once
#include <string>
#include <glm/glm.hpp>
#include "model.h"
#include "app/Transform.h"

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
    virtual void horrorIdle(float) {}
    void draw(const Shader& s) const { 
        if (model) model->Draw(s, current.matrix(), tint, emissive); }
    glm::vec3 center() const{
        if(!model) return current.position;
        glm::vec3 local = (model->minBounds + model->maxBounds)*0.5f;
        return glm::vec3(current.matrix()* glm::vec4(local,1.0f));
    }   
};
