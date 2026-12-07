#pragma once
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "core/Shader.h"
#include "core/bridge/Camera.h"

// What the HUD shows this frame.
struct HudState {
    std::string sceneName;
    CameraMode  mode = CameraMode::FirstPerson;
    std::string prompt;          // e.g. "Press E to inspect Piano"; empty = hidden
    bool        horror = false;
    bool        busy = false;    // an interaction is playing
};

// 2D overlay: the 4 view buttons (Top / Front / Side / Perspective), scene name,
// interaction prompt and a controls hint. Coordinates are window pixels, origin top-left.
class Hud {
public:
    enum Button { None = -1, Top = 0, Front = 1, Side = 2, Perspective = 3 };

    Hud();                       // needs a GL context
    ~Hud();
    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;

    void draw(int winW, int winH, const HudState& state);

    // Which button is under the mouse (window coordinates), or None.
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
