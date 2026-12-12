#include "app/Player.h"
#include "model.h"
#include <cmath>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
#include <string>

namespace {
const glm::vec3 WORLD_UP(0.0f, 1.0f, 0.0f);
const float MOVE_SPEED = 2.5f;
const float ARROW_TURN_SPEED = 90.0f;
const float EYE_HEIGHT = 1.7f;
const float PLAYER_HEIGHT = 1.8f;
const float MODEL_YAW_OFFSET = 180.0f;
const float MODEL_STAND_UP = 90.0f;
const float WALK_FPS = 7.75f;  
const int   MAX_WALK_FRAMES = 16;  
const float BODY_RADIUS = 0.3f; 
const float LOW_OBSTACLE = 0.15f;
const float HIGH_OBSTACLE = 2.0f;    
const char* MODEL_PATH = "assets/player/player.obj";
}
void Player::load() {
    clear();
    if (std::filesystem::exists(MODEL_PATH))
        idleModel.load(MODEL_PATH);

    for (int i = 0; i < MAX_WALK_FRAMES; ++i) {
        std::string path = "assets/player/walk_" + std::to_string(i) + ".obj";
        if (!std::filesystem::exists(path))
            break;
        walkFrames.emplace_back(path);
    }
}

void Player::clear() {
    walkFrames.clear();
    idleModel.clear();
}
glm::vec3 Player::front() const {
    float yawRad = glm::radians(yawDeg - 90.0);
    float pitchRad = glm::radians(pitchDeg);
    glm::vec3 f;
    f.x = std::cos(yawRad) * std::cos(pitchRad);
    f.y = std::sin(pitchRad);
    f.z = std::sin(yawRad) * std::cos(pitchRad);
    return glm::normalize(f);
}
glm::vec3 Player::flatFront() const {
    float yawRad = glm::radians(yawDeg - 90.0);
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0, std::sin(yawRad)));
}

glm::vec3 Player::right() const {
    return glm::normalize(glm::cross(flatFront(), WORLD_UP));
}

glm::vec3 Player::eyePosition() const {
    return position + glm::vec3(0.0, EYE_HEIGHT, 0.0);
}
void Player::setObstacles(const AABB& forWalkArea, const std::vector<AABB>& boxes) {
    obstacleArea = forWalkArea;
    obstacles = boxes;
}

AABB Player::boxOf(const Model& model, const glm::mat4& matrix) {
    AABB box{glm::vec3(1e9f), glm::vec3(-1e9f)};
    for (int i = 0; i < 8; ++i) {
        glm::vec3 corner((i & 1) ? model.maxBounds.x : model.minBounds.x,
                         (i & 2) ? model.maxBounds.y : model.minBounds.y,
                         (i & 4) ? model.maxBounds.z : model.minBounds.z);
        glm::vec3 world = glm::vec3(matrix * glm::vec4(corner, 1.0f));
        box.min = glm::min(box.min, world);
        box.max = glm::max(box.max, world);
    }
    return box;
}

bool Player::blockedAt(const glm::vec3& p) const {
    for (const AABB& b : obstacles) {
        if (b.max.y < LOW_OBSTACLE || b.min.y > HIGH_OBSTACLE) continue;
        if (p.x > b.min.x - BODY_RADIUS && p.x < b.max.x + BODY_RADIUS &&
            p.z > b.min.z - BODY_RADIUS && p.z < b.max.z + BODY_RADIUS)
            return true;
    }
    return false;
}
void Player::processInput(GLFWwindow* w, float dt, const AABB& walkArea) {
    float turn = ARROW_TURN_SPEED * dt;
    if (glfwGetKey(w, GLFW_KEY_LEFT)  == GLFW_PRESS) 
        yawDeg -= turn;
    if (glfwGetKey(w, GLFW_KEY_RIGHT) == GLFW_PRESS) 
        yawDeg += turn;
    if (glfwGetKey(w, GLFW_KEY_UP)    == GLFW_PRESS) 
        pitchDeg += turn;
    if (glfwGetKey(w, GLFW_KEY_DOWN)  == GLFW_PRESS) 
        pitchDeg -= turn;
    pitchDeg = glm::clamp<float>(pitchDeg, -89.0, 89.0);

    glm::vec3 move(0.0);
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) 
        move += flatFront();
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) 
        move -= flatFront();
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) 
        move += right();
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) 
        move -= right();
    if (glm::length(move) > 0.0f) {
        glm::vec3 step = glm::normalize(move) * (MOVE_SPEED * dt);
        bool sameRoom = (walkArea.min == obstacleArea.min && walkArea.max == obstacleArea.max);
        if (!sameRoom || blockedAt(position)) {
            position += step;
        } else {
            if (!blockedAt(position + glm::vec3(step.x, 0.0f, 0.0f))) 
                position.x += step.x;
            if (!blockedAt(position + glm::vec3(0.0f, 0.0f, step.z)))   
                position.z += step.z;
        }
    }
    moving = glm::length(move) > 0.0f;
    if (moving) 
        walkTime += dt;
    else          
        walkTime = 0.0f;

    glm::vec3 before = position;
    position.x = glm::clamp(position.x, walkArea.min.x, walkArea.max.x);
    position.z = glm::clamp(position.z, walkArea.min.z, walkArea.max.z);
    bool blocked = (position != before);
    hitBoundary = blocked && !wasBlocked;
    wasBlocked = blocked;
}
void Player::draw(const Shader& lit) const {
    if (!visible) 
        return;

    const Model* ref;
    if (!walkFrames.empty()) {
        ref = &walkFrames[0];
    } else {
        ref = &idleModel;
    }
    if (!ref || ref->meshes.empty()) 
        return;

    const Model* pose = &idleModel;
    if (moving && !walkFrames.empty()) {
        int i = static_cast<int>(walkTime * WALK_FPS) % static_cast<int>(walkFrames.size());
        pose = &walkFrames[i];
    }
    if (!pose || pose->meshes.empty()) 
        pose = ref;

    glm::mat4 standUp = glm::rotate(glm::mat4(1.0), glm::radians(MODEL_STAND_UP), glm::vec3(1.0, 0.0, 0.0));
    glm::vec3 a = glm::vec3(standUp * glm::vec4(idleModel.minBounds, 1.0));
    glm::vec3 b = glm::vec3(standUp * glm::vec4(idleModel.maxBounds, 1.0));
    glm::vec3 lo = glm::min(a, b), hi = glm::max(a, b);

    float height = hi.y - lo.y;
    float s;
    if (height > 0.0) {
        s = PLAYER_HEIGHT / height;
    } else {
        s = 1.0;
    }
    glm::vec3 c = (lo + hi) * float{0.5};

    glm::mat4 model(1.0);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(MODEL_YAW_OFFSET - yawDeg), WORLD_UP);
    model = glm::scale(model, glm::vec3(s));
    model = glm::translate(model, glm::vec3(-c.x, -lo.y, -c.z));
    model = model * standUp;
    pose->Draw(lit, model);
}
