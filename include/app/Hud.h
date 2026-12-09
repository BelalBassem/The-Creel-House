#pragma once
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "app/Shader.h"
#include "app/bridge/Camera.h"

struct HudState {
    std::string sceneName;
    CameraMode  mode = CameraMode::FirstPerson;
    std::string prompt;
    bool        horror = false;
    bool        busy = false;
};

class Hud {
public:
    enum Button { None = -1, Top = 0, Front = 1, Side = 2, Perspective = 3 };

    Hud();
    ~Hud();
    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;

    void draw(int winW, int winH, const HudState& state);

    Button buttonAt(double x, double y, int winW, int winH) const;

private:
    struct Vertex { glm::vec2 pos; glm::vec4 color; };

    void rect(float x, float y, float w, float h, const glm::vec4& color);
    void text(float x, float y, const std::string& s, float scale, const glm::vec4& color);
    float textWidth(const std::string& s, float scale) const;
    void flush(int winW, int winH);

    struct Rect { float x, y, w, h; };
    Rect buttonRect(int i, int winW, int winH) const;

    std::unique_ptr<Shader> m_shader;
    unsigned int m_vao = 0, m_vbo = 0;
    std::vector<Vertex> m_verts;
};
