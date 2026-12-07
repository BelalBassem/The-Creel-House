#pragma once
// STAND-IN for Azar's player/Player.h (README §5.4). Used only until that file exists.
// Minimal free-walk: WASD moves (time-based), arrows turn, clamped to walkArea. No model.
#include <cmath>
#include <glm/glm.hpp>
#include "core/GL.h"
#include "core/AABB.h"

class Shader;

class Player {
public:
    void processInput(GLFWwindow* w, float dt, const AABB& walkArea) {
        const float turn = 90.0f * dt, speed = 2.5f * dt;
        if (glfwGetKey(w, GLFW_KEY_LEFT)  == GLFW_PRESS) yawDeg   -= turn;
        if (glfwGetKey(w, GLFW_KEY_RIGHT) == GLFW_PRESS) yawDeg   += turn;
        if (glfwGetKey(w, GLFW_KEY_UP)    == GLFW_PRESS) pitchDeg += turn;
        if (glfwGetKey(w, GLFW_KEY_DOWN)  == GLFW_PRESS) pitchDeg -= turn;
        pitchDeg = glm::clamp(pitchDeg, -80.0f, 80.0f);

        const float y = glm::radians(yawDeg);
        const glm::vec3 fwd(std::sin(y), 0.0f, -std::cos(y));
        const glm::vec3 right(std::cos(y), 0.0f, std::sin(y));
        glm::vec3 move(0.0f);
        if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) move += fwd;
        if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) move -= fwd;
        if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) move += right;
        if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) move -= right;
        if (glm::length(move) > 0.0f) position += glm::normalize(move) * speed;

        position.x = glm::clamp(position.x, walkArea.min.x, walkArea.max.x);
        position.z = glm::clamp(position.z, walkArea.min.z, walkArea.max.z);
    }

    void draw(const Shader&) const {}

    glm::vec3 position{0.0f};     // feet
    float yawDeg = 0.0f;          // 0 = looking down -Z, positive turns right
    float pitchDeg = 0.0f;
};
