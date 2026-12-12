#pragma once
#include <deque>
#include "model.h"
#include <glm/glm.hpp>
#include "app/GL.h"
#include "app/AABB.h"
#include <vector>

class Shader;

class Player {
public:
    void load();
    void clear();
    void processInput(GLFWwindow* w, float dt, const AABB& walkArea);
    void draw(const Shader& lit) const;

    glm::vec3 front() const;
    glm::vec3 flatFront() const;
    glm::vec3 right() const;
    glm::vec3 eyePosition() const;
    void setObstacles(const AABB& forWalkArea, const std::vector<AABB>& boxes);
    static AABB boxOf(const Model& model, const glm::mat4& matrix);

    glm::vec3 position{0.0};
    float yawDeg = 0.0;
    float pitchDeg = 0.0;
    bool  visible = true;
    bool  hitBoundary = false;

private:
    Model idleModel;
    bool wasBlocked = false;
    std::deque<Model> walkFrames;
    bool  moving = false;
    float walkTime = 0.0f;
    bool blockedAt(const glm::vec3& p) const;
    std::vector<AABB> obstacles;
    AABB obstacleArea;
};
