#include "core/Hud.h"
#include "core/GL.h"

#include <cstddef>
#include <glm/gtc/matrix_transform.hpp>
#include "stb_easy_font.h"

namespace {

const char* kLabels[4] = {"TOP  [F1]", "FRONT  [F2]", "SIDE  [F3]", "PERSPECTIVE  [F4]"};

constexpr float kMargin = 16.0f, kGap = 8.0f, kButtonH = 34.0f, kButtonPad = 14.0f;
constexpr float kButtonText = 1.6f;
constexpr float kGlyphH = 7.0f;            // stb_easy_font cap height in its own pixels

const glm::vec4 kWhite(1.0f), kGrey(0.75f, 0.75f, 0.78f, 1.0f), kRed(0.95f, 0.15f, 0.12f, 1.0f);

const char* modeName(CameraMode m) {
    switch (m) {
    case CameraMode::FirstPerson: return "FIRST PERSON";
    case CameraMode::ThirdPerson: return "THIRD PERSON";
    case CameraMode::Top:         return "TOP VIEW";
    case CameraMode::Front:       return "FRONT VIEW";
    case CameraMode::Side:        return "SIDE VIEW";
    }
    return "";
}

bool isActive(int button, CameraMode m) {
    switch (button) {
    case Hud::Top:   return m == CameraMode::Top;
    case Hud::Front: return m == CameraMode::Front;
    case Hud::Side:  return m == CameraMode::Side;
    default:         return m == CameraMode::FirstPerson || m == CameraMode::ThirdPerson;
    }
}

} // namespace

Hud::Hud() {
    m_shader = std::make_unique<Shader>(std::string(SHADER_DIR) + "hud.vert", std::string(SHADER_DIR) + "hud.frag");
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

Hud::~Hud() {
    glDeleteBuffers(1, &m_vbo);
    glDeleteVertexArrays(1, &m_vao);
}

void Hud::rect(float x, float y, float w, float h, const glm::vec4& c) {
    const Vertex a{{x, y}, c}, b{{x + w, y}, c}, d{{x + w, y + h}, c}, e{{x, y + h}, c};
    m_verts.insert(m_verts.end(), {a, b, d, a, d, e});
}

float Hud::textWidth(const std::string& s, float scale) const {
    std::string copy = s;
    return stb_easy_font_width(copy.data()) * scale;
}

void Hud::text(float x, float y, const std::string& s, float scale, const glm::vec4& color) {
    // stb_easy_font emits quads of {x, y, z, rgba8}; we turn each quad into 2 triangles.
    struct EasyVert { float x, y, z; unsigned char c[4]; };
    static EasyVert buf[8192];
    std::string copy = s;
    unsigned char unused[4] = {255, 255, 255, 255};
    const int quads = stb_easy_font_print(0, 0, copy.data(), unused, buf, sizeof(buf));
    for (int q = 0; q < quads; ++q) {
        Vertex v[4];
        for (int k = 0; k < 4; ++k) {
            const EasyVert& e = buf[q * 4 + k];
            v[k] = Vertex{{x + e.x * scale, y + e.y * scale}, color};
        }
        m_verts.insert(m_verts.end(), {v[0], v[1], v[2], v[0], v[2], v[3]});
    }
}

Hud::Rect Hud::buttonRect(int i, int winW, int /*winH*/) const {
    // Right-aligned row along the top edge.
    float x = static_cast<float>(winW) - kMargin;
    for (int b = 3; b >= i; --b) {
        x -= textWidth(kLabels[b], kButtonText) + 2 * kButtonPad;
        if (b > i) x -= kGap;
    }
    return {x, kMargin, textWidth(kLabels[i], kButtonText) + 2 * kButtonPad, kButtonH};
}

Hud::Button Hud::buttonAt(double x, double y, int winW, int winH) const {
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, winW, winH);
        if (x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h) return static_cast<Button>(i);
    }
    return None;
}

void Hud::draw(int winW, int winH, const HudState& st) {
    if (winW <= 0 || winH <= 0 || !m_shader->valid()) return;
    m_verts.clear();

    // View buttons.
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, winW, winH);
        const bool on = isActive(i, st.mode);
        rect(r.x, r.y, r.w, r.h, on ? glm::vec4(0.75f, 0.12f, 0.10f, 0.92f) : glm::vec4(0.06f, 0.06f, 0.08f, 0.75f));
        const glm::vec4 border = on ? glm::vec4(1.0f, 0.45f, 0.4f, 1.0f) : glm::vec4(0.45f, 0.45f, 0.5f, 0.9f);
        rect(r.x, r.y, r.w, 2, border);
        rect(r.x, r.y + r.h - 2, r.w, 2, border);
        rect(r.x, r.y, 2, r.h, border);
        rect(r.x + r.w - 2, r.y, 2, r.h, border);
        text(r.x + kButtonPad, r.y + (r.h - kGlyphH * kButtonText) * 0.5f, kLabels[i], kButtonText, kWhite);
    }

    // Scene name, current view, horror indicator.
    text(kMargin, kMargin, st.sceneName, 2.6f, kWhite);
    text(kMargin, kMargin + 30, std::string("VIEW: ") + modeName(st.mode), 1.5f, kGrey);
    if (st.horror) text(kMargin, kMargin + 52, "HORROR MODE", 1.8f, kRed);

    // Interaction prompt, bottom centre.
    if (!st.prompt.empty() && !st.busy) {
        const float scale = 2.0f, w = textWidth(st.prompt, scale) + 32, h = kGlyphH * scale + 20;
        const float x = (winW - w) * 0.5f, y = winH - 90.0f;
        rect(x, y, w, h, glm::vec4(0.0f, 0.0f, 0.0f, 0.7f));
        text(x + 16, y + 10, st.prompt, scale, kWhite);
    }

    // Controls hint, bottom left.
    text(kMargin, winH - kMargin - kGlyphH * 1.3f,
         "WASD move   ARROWS look   E interact   1/2 rooms   F1-F4 views   L light   H horror   ESC quit",
         1.3f, glm::vec4(0.8f, 0.8f, 0.85f, 0.8f));

    flush(winW, winH);
}

void Hud::flush(int winW, int winH) {
    if (m_verts.empty()) return;

    const GLboolean depth = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_shader->use();
    m_shader->setMat4("u_Projection", glm::ortho(0.0f, float(winW), float(winH), 0.0f));
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m_verts.size() * sizeof(Vertex), m_verts.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(m_verts.size()));
    glBindVertexArray(0);

    glDisable(GL_BLEND);
    if (depth) glEnable(GL_DEPTH_TEST);
}
