#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "app/GL.h"
#include "app/AABB.h"
#include <vector>

class Model;
class Shader;

class Player {
public:
    Player();
    ~Player();

    void processInput(GLFWwindow* w, float dt, const AABB& walkArea);
    void draw(const Shader& lit) const;

    glm::vec3 front() const;
    glm::vec3 flatFront() const;
    glm::vec3 right() const;
    glm::vec3 eyePosition() const;

    glm::vec3 position{0.0f};
    float yawDeg = 0.0f;
    float pitchDeg = 0.0f;
    bool  visible = true;
    bool  hitBoundary = false;

private:
    std::unique_ptr<Model> m_model;
    bool m_wasBlocked = false;
        std::vector<std::unique_ptr<Model>> m_walkFrames;   
    bool  m_moving = false;                             
    float m_walkTime = 0.0f;

};