#ifndef CAMERA_H
#define CAMERA_H

#include <glad.h>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "app/AABB.h"
#include "app/Player.h"

enum class CameraMode { FirstPerson, ThirdPerson, Top, Front, Side };

class Camera {
public:
    glm::vec3 Position{0.0f, 1.7f, 0.0f};
    glm::vec3 Front{0.0f, 0.0f, -1.0f};
    glm::vec3 Up{0.0f, 1.0f, 0.0f};
    glm::vec3 Right{1.0f, 0.0f, 0.0f};
    glm::vec3 WorldUp{0.0f, 1.0f, 0.0f};
    glm::mat4 GetViewMatrix() const { return glm::lookAt(Position, Position + Front, Up); }
    glm::mat4 view() const { return GetViewMatrix(); }

    glm::mat4 projection(float aspect) const {
        float fov = FOV_DEG;
        if (isNav(cameraMode) || poseOverride)
            fov = glm::clamp(FOV_DEG + fovOffset, 20.0f, 100.0f);
        return glm::perspective(glm::radians(fov), aspect, 0.05f, 200.0f);
    }

    glm::vec3 position() const { return Position; }
    glm::vec3 front() const { return Front; }
        void setMode(CameraMode m) {
        if (isNav(cameraMode))
            lastNav = cameraMode;
        cameraMode = m;
    }
    CameraMode mode() const { return cameraMode; }
    void togglePerspective() {
        if (cameraMode == CameraMode::FirstPerson)
            cameraMode = CameraMode::ThirdPerson;
        else if (cameraMode == CameraMode::ThirdPerson)
            cameraMode = CameraMode::FirstPerson;
        else
            cameraMode = lastNav;
    }
    void frameScene(const AABB& roomBox) { room = roomBox; }
        void follow(Player& p, float dt) {
        time += dt;
        poseOverride = false;
        p.visible = (cameraMode != CameraMode::FirstPerson);
        Up = WorldUp;
        const glm::vec3 eye = p.eyePosition();
        const glm::vec3 c = room.center(), s = room.size();
        const float t = std::tan(glm::radians(FOV_DEG) * 0.5f);

        switch (cameraMode) {
        case CameraMode::FirstPerson:
            Position = eye;
            Front = p.front();
            break;
        case CameraMode::ThirdPerson:
            Position = eye - p.flatFront() * TP_DISTANCE + p.right() * TP_SHOULDER + WorldUp * TP_HEIGHT;
            Position.x = glm::clamp(Position.x, room.min.x + WALL_GAP, room.max.x - WALL_GAP);
            Position.z = glm::clamp(Position.z, room.min.z + WALL_GAP, room.max.z - WALL_GAP);
            Front = glm::normalize(eye + p.front() * 3.0f - Position);
            break;
        case CameraMode::Top: {
            float d = std::max(s.z / (2 * t), s.x / (2 * t * ASPECT)) * MARGIN;
            Position = glm::vec3(c.x, room.max.y + d, c.z);
            Front = glm::vec3(0.0f, -1.0f, 0.0f);
            Up = glm::vec3(0.0f, 0.0f, -1.0f);
            break;
        }
        case CameraMode::Front: {
            float d = std::max(s.y / (2 * t), s.x / (2 * t * ASPECT)) * MARGIN;
            Position = glm::vec3(c.x, c.y, room.max.z + d);
            Front = glm::vec3(0.0f, 0.0f, -1.0f);
            break;
        }
        case CameraMode::Side: {
            float d = std::max(s.y / (2 * t), s.z / (2 * t * ASPECT)) * MARGIN;
            Position = glm::vec3(room.max.x + d, c.y, c.z);
            Front = glm::vec3(-1.0f, 0.0f, 0.0f);
            break;
        }
        }
        applyHorrorEffects();
    }
        void setPose(const glm::vec3& pos, const glm::vec3& target) {
        Position = pos;
        Front = glm::normalize(target - pos);
        Up = WorldUp;
        poseOverride = true;
        applyHorrorEffects();
    }

    void setShake(float amplitude, float frequency) { shakeAmp = std::max(amplitude, 0.0f); shakeFreq = frequency; }
    void setRoll(float degrees)      { rollDeg = degrees; }
    void setFovOffset(float degrees) { fovOffset = degrees; }
    private:
    static bool isNav(CameraMode m) { return m == CameraMode::FirstPerson || m == CameraMode::ThirdPerson; }

    void applyHorrorEffects() {
        if (shakeAmp > 0.0f) {
            glm::vec3 right = glm::normalize(glm::cross(Front, Up));
            float w = time * shakeFreq * 6.2832f;
            Position += right * (std::sin(w) * shakeAmp)
                      + Up    * (std::sin(w * 1.37f + 1.0f) * shakeAmp);
        }
        if (rollDeg != 0.0f) {
            glm::mat4 r = glm::rotate(glm::mat4(1.0f), glm::radians(rollDeg), Front);
            Up = glm::vec3(r * glm::vec4(Up, 0.0f));
        }
        Right = glm::normalize(glm::cross(Front, Up));
    }
        static constexpr float FOV_DEG     = 60.0f;
    static constexpr float ASPECT      = 16.0f / 9.0f;
    static constexpr float TP_DISTANCE = 2.2f;
    static constexpr float TP_SHOULDER = 0.45f;
    static constexpr float TP_HEIGHT   = 0.25f;
    static constexpr float WALL_GAP    = 0.2f;
    static constexpr float MARGIN      = 1.1f;

    CameraMode cameraMode = CameraMode::FirstPerson, lastNav = CameraMode::FirstPerson;
    AABB  room;
    bool  poseOverride = false;
    float time = 0.0f, shakeAmp = 0.0f, shakeFreq = 0.0f;
    float rollDeg = 0.0f, fovOffset = 0.0f;
};
#endif