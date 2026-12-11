#include "app/Player.h"
#include "model.h"
#include <cmath>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>

namespace {
const glm::vec3 WORLD_UP(0.0f, 1.0f, 0.0f);
const float MOVE_SPEED       = 2.5f;
const float ARROW_TURN_SPEED = 90.0f;
const float EYE_HEIGHT       = 1.7f;
const float PLAYER_HEIGHT    = 1.8f;
const float MODEL_YAW_OFFSET = 180.0f;
const float MODEL_STAND_UP   = 90.0f;
const char* MODEL_PATH       = "assets/player/player.obj";
}
Player::Player() {
    if (std::filesystem::exists(MODEL_PATH))
        m_model = std::make_unique<Model>(MODEL_PATH);
}

Player::~Player() = default;
glm::vec3 Player::front() const {
    float yawRad   = glm::radians(yawDeg - 90.0f);
    float pitchRad = glm::radians(pitchDeg);
    glm::vec3 f;
    f.x = std::cos(yawRad) * std::cos(pitchRad);
    f.y = std::sin(pitchRad);
    f.z = std::sin(yawRad) * std::cos(pitchRad);
    return glm::normalize(f);
}
glm::vec3 Player::flatFront() const {
    float yawRad = glm::radians(yawDeg - 90.0f);
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0f, std::sin(yawRad)));
}

glm::vec3 Player::right() const {
    return glm::normalize(glm::cross(flatFront(), WORLD_UP));
}

glm::vec3 Player::eyePosition() const {
    return position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
}
void Player::processInput(GLFWwindow* w, float dt, const AABB& walkArea) {
    float turn = ARROW_TURN_SPEED * dt;
    if (glfwGetKey(w, GLFW_KEY_LEFT)  == GLFW_PRESS) yawDeg   -= turn;
    if (glfwGetKey(w, GLFW_KEY_RIGHT) == GLFW_PRESS) yawDeg   += turn;
    if (glfwGetKey(w, GLFW_KEY_UP)    == GLFW_PRESS) pitchDeg += turn;
    if (glfwGetKey(w, GLFW_KEY_DOWN)  == GLFW_PRESS) pitchDeg -= turn;
    pitchDeg = glm::clamp(pitchDeg, -89.0f, 89.0f);

    glm::vec3 move(0.0f);
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) move += flatFront();
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) move -= flatFront();
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) move += right();
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) move -= right();
    if (glm::length(move) > 0.0f)
        position += glm::normalize(move) * (MOVE_SPEED * dt);

    glm::vec3 before = position;
    position.x = glm::clamp(position.x, walkArea.min.x, walkArea.max.x);
    position.z = glm::clamp(position.z, walkArea.min.z, walkArea.max.z);
    bool blocked = (position != before);
    hitBoundary = blocked && !m_wasBlocked;
    m_wasBlocked = blocked;
}
void Player::draw(const Shader& lit) const {
    if (!visible || !m_model || m_model->meshes.empty()) return;

    glm::mat4 standUp = glm::rotate(glm::mat4(1.0f), glm::radians(MODEL_STAND_UP), glm::vec3(1.0f, 0.0f, 0.0f));
    glm::vec3 a  = glm::vec3(standUp * glm::vec4(m_model->minBounds, 1.0f));
    glm::vec3 b  = glm::vec3(standUp * glm::vec4(m_model->maxBounds, 1.0f));
    glm::vec3 lo = glm::min(a, b), hi = glm::max(a, b);

    float height = hi.y - lo.y;
    float s = (height > 0.0f) ? PLAYER_HEIGHT / height : 1.0f;
    glm::vec3 c = (lo + hi) * 0.5f;

    glm::mat4 model(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(MODEL_YAW_OFFSET - yawDeg), WORLD_UP);
    model = glm::scale(model, glm::vec3(s));
    model = glm::translate(model, glm::vec3(-c.x, -lo.y, -c.z));
    model = model * standUp;
    m_model->Draw(lit, model);
}