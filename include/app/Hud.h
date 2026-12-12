#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "shader.h"
#include "camera.h"

struct HudState {
    std::string sceneName;
    CameraMode mode = CameraMode::FirstPerson;
    std::string message;
    bool horror = false;
    bool busy = false;
};

class Hud {
public:
    enum Button { None = -1, Top = 0, Front = 1, Side = 2, Perspective = 3 };
    void init();
    void clear();
    void draw(int winW, int winH, const HudState& state);
    Button buttonAt(double x, double y, int winW, int winH) const;

private:
    struct Vertex { glm::vec2 pos; glm::vec4 color; };
    struct Rect { float x, y, w, h; };

    void rect(float x, float y, float w, float h, const glm::vec4& color);
    void text(float x, float y, const std::string& s, float scale, const glm::vec4& color);
    float textWidth(const std::string& s, float scale) const;
    Rect buttonRect(int i, int winW) const;

    Shader shader;
    unsigned int vao = 0, vbo = 0;
    std::vector<Vertex> verts;
};
