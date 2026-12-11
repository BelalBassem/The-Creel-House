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
        if (isNav(m_mode) || m_override)
            fov = glm::clamp(FOV_DEG + m_fovOffset, 20.0f, 100.0f);
        return glm::perspective(glm::radians(fov), aspect, 0.05f, 200.0f);
    }

    glm::vec3 position() const { return Position; }
    glm::vec3 front() const { return Front; }
        void setMode(CameraMode m) {
        if (isNav(m_mode)) m_lastNav = m_mode;
        m_mode = m;
    }
    CameraMode mode() const { return m_mode; }
    void togglePerspective() {
        if (m_mode == CameraMode::FirstPerson)      m_mode = CameraMode::ThirdPerson;
        else if (m_mode == CameraMode::ThirdPerson) m_mode = CameraMode::FirstPerson;
        else                                        m_mode = m_lastNav;
    }
    void frameScene(const AABB& roomBox) { m_room = roomBox; }
        void follow(Player& p, float dt) {
        m_time += dt;
        m_override = false;
        p.visible = (m_mode != CameraMode::FirstPerson);
        Up = WorldUp;
        const glm::vec3 eye = p.eyePosition();
        const glm::vec3 c = m_room.center(), s = m_room.size();
        const float t = std::tan(glm::radians(FOV_DEG) * 0.5f);

        switch (m_mode) {
        case CameraMode::FirstPerson:
            Position = eye;
            Front = p.front();
            break;
        case CameraMode::ThirdPerson:
            Position = eye - p.flatFront() * TP_DISTANCE + p.right() * TP_SHOULDER + WorldUp * TP_HEIGHT;
            Position.x = glm::clamp(Position.x, m_room.min.x + WALL_GAP, m_room.max.x - WALL_GAP);
            Position.z = glm::clamp(Position.z, m_room.min.z + WALL_GAP, m_room.max.z - WALL_GAP);
            Front = glm::normalize(eye + p.front() * 3.0f - Position);
            break;
        case CameraMode::Top: {
            float d = std::max(s.z / (2 * t), s.x / (2 * t * ASPECT)) * MARGIN;
            Position = glm::vec3(c.x, m_room.max.y + d, c.z);
            Front = glm::vec3(0.0f, -1.0f, 0.0f);
            Up = glm::vec3(0.0f, 0.0f, -1.0f);
            break;
        }
        case CameraMode::Front: {
            float d = std::max(s.y / (2 * t), s.x / (2 * t * ASPECT)) * MARGIN;
            Position = glm::vec3(c.x, c.y, m_room.max.z + d);
            Front = glm::vec3(0.0f, 0.0f, -1.0f);
            break;
        }
        case CameraMode::Side: {
            float d = std::max(s.y / (2 * t), s.z / (2 * t * ASPECT)) * MARGIN;
            Position = glm::vec3(m_room.max.x + d, c.y, c.z);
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
        m_override = true;
        applyHorrorEffects();
    }

    void setShake(float amplitude, float frequency) { m_shakeAmp = std::max(amplitude, 0.0f); m_shakeFreq = frequency; }
    void setRoll(float degrees)      { m_rollDeg = degrees; }
    void setFovOffset(float degrees) { m_fovOffset = degrees; }
    private:
    static bool isNav(CameraMode m) { return m == CameraMode::FirstPerson || m == CameraMode::ThirdPerson; }

    void applyHorrorEffects() {
        if (m_shakeAmp > 0.0f) {
            glm::vec3 right = glm::normalize(glm::cross(Front, Up));
            float w = m_time * m_shakeFreq * 6.2832f;
            Position += right * (std::sin(w) * m_shakeAmp)
                      + Up    * (std::sin(w * 1.37f + 1.0f) * m_shakeAmp);
        }
        if (m_rollDeg != 0.0f) {
            glm::mat4 r = glm::rotate(glm::mat4(1.0f), glm::radians(m_rollDeg), Front);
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

    CameraMode m_mode = CameraMode::FirstPerson, m_lastNav = CameraMode::FirstPerson;
    AABB  m_room;
    bool  m_override = false;
    float m_time = 0.0f, m_shakeAmp = 0.0f, m_shakeFreq = 0.0f;
    float m_rollDeg = 0.0f, m_fovOffset = 0.0f;
};
#endif