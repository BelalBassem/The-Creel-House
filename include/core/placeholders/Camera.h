#pragma once
// STAND-IN for Azar's player/Camera.h (README §5.4). Used only until that file exists.
// Enough to walk around and test the engine: first/third person, and simple
// Top/Front/Side views framing roomBox. Horror tools are accepted and ignored.
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "core/AABB.h"
#include "core/bridge/Player.h"

enum class CameraMode { FirstPerson, ThirdPerson, Top, Front, Side };

class Camera {
public:
    glm::mat4 view() const { return glm::lookAt(m_pos, m_pos + m_front, m_up); }
    glm::mat4 projection(float aspect) const {
        return glm::perspective(glm::radians(kFovDeg), aspect, 0.05f, 200.0f);
    }
    glm::vec3 position() const { return m_pos; }
    glm::vec3 front() const { return m_front; }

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

    // Engine hook (proposed addition to README §5.4): place the camera from the player.
    void follow(const Player& p, float /*dt*/) {
        const float y = glm::radians(p.yawDeg), x = glm::radians(p.pitchDeg);
        const glm::vec3 look(std::cos(x) * std::sin(y), std::sin(x), -std::cos(x) * std::cos(y));
        const glm::vec3 eye = p.position + glm::vec3(0.0f, 1.7f, 0.0f);
        const glm::vec3 c = m_room.center(), s = m_room.size();
        const float t = std::tan(glm::radians(kFovDeg) * 0.5f), aspect = 16.0f / 9.0f;
        m_up = glm::vec3(0.0f, 1.0f, 0.0f);

        switch (m_mode) {
        case CameraMode::FirstPerson:
            m_pos = eye; m_front = look; break;
        case CameraMode::ThirdPerson: {
            const glm::vec3 flat(std::sin(y), 0.0f, -std::cos(y));
            const glm::vec3 right(std::cos(y), 0.0f, std::sin(y));
            m_pos = eye - flat * 2.5f + right * 0.5f + glm::vec3(0.0f, 0.3f, 0.0f);
            m_front = glm::normalize(eye + look * 3.0f - m_pos); break;
        }
        case CameraMode::Top: {
            const float d = std::max(s.z / (2 * t), s.x / (2 * t * aspect)) * 1.1f;
            m_pos = glm::vec3(c.x, m_room.max.y + d, c.z);
            m_front = glm::vec3(0.0f, -1.0f, 0.0f); m_up = glm::vec3(0.0f, 0.0f, -1.0f); break;
        }
        case CameraMode::Front: {
            const float d = std::max(s.y / (2 * t), s.x / (2 * t * aspect)) * 1.1f;
            m_pos = glm::vec3(c.x, c.y, m_room.max.z + d);
            m_front = glm::vec3(0.0f, 0.0f, -1.0f); break;
        }
        case CameraMode::Side: {
            const float d = std::max(s.y / (2 * t), s.z / (2 * t * aspect)) * 1.1f;
            m_pos = glm::vec3(m_room.max.x + d, c.y, c.z);
            m_front = glm::vec3(-1.0f, 0.0f, 0.0f); break;
        }
        }
    }

    void setShake(float, float) {}
    void setRoll(float) {}
    void setFovOffset(float) {}

private:
    static bool isNav(CameraMode m) { return m == CameraMode::FirstPerson || m == CameraMode::ThirdPerson; }
    static constexpr float kFovDeg = 60.0f;

    CameraMode m_mode = CameraMode::FirstPerson, m_lastNav = CameraMode::FirstPerson;
    glm::vec3 m_pos{0.0f, 1.7f, 0.0f}, m_front{0.0f, 0.0f, -1.0f}, m_up{0.0f, 1.0f, 0.0f};
    AABB m_room;
};
