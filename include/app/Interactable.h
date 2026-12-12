#pragma once
#include <string>
#include <glm/glm.hpp>
#include "model.h"
#include "app/Transform.h"

class Shader;

class Interactable {
public:
    std::string name;
    Model* model = nullptr;
    Transform base;
    Transform current;
    glm::vec3 scale = {1,1,1};
    glm::vec3 glow = {0,0,0};
    float range = 2.0;
    float maxAngleDegree = 30.0;
    glm::vec3 cameraPosition = {0,0,0};
    glm::vec3 cameraNormal = {0,0,0};
    float duration = 3.0;

    virtual void animate(float t, float dt) = 0;
    virtual void reset(){ 
        current = base; 
        scale = glm::vec3(1); 
        glow = glm::vec3(0); 
    }
    virtual void horrorIdle(float) {}
    void draw(const Shader& s) const { 
        if (model) 
            model->Draw(s, current.matrix(), scale, glow); 
    }
    glm::vec3 center() const{
        if(!model) 
            return current.position;
        glm::vec3 local = (model->minBounds + model->maxBounds) / 2.0f;
        return glm::vec3(current.matrix()* glm::vec4(local,1.0));
    }   
};
