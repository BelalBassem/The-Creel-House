#include "app/Hud.h"
#include "app/GL.h"

#include <cstddef>
#include <glm/gtc/matrix_transform.hpp>
#include "stb_easy_font.h"

const char* BUTTON_LABELS[4] = {"TOP  [F1]", "FRONT  [F2]", "SIDE  [F3]", "PERSPECTIVE  [F4]"};

const float MARGIN = 16.0f;
const float BUTTON_GAP = 8.0f;
const float BUTTON_H = 34.0f;
const float BUTTON_PAD = 14.0f;
const float BUTTON_TEXT = 1.6f;
const float GLYPH_H = 7.0f;

const glm::vec4 WHITE(1.0f);
const glm::vec4 GREY(0.75f, 0.75f, 0.78f, 1.0f);
const glm::vec4 RED(0.95f, 0.15f, 0.12f, 1.0f);
const glm::vec4 HELP_COLOR(0.8f, 0.8f, 0.85f, 0.8f);
const glm::vec4 PROMPT_BOX(0.0f, 0.0f, 0.0f, 0.7f);
const glm::vec4 BUTTON_ON(0.75f, 0.12f, 0.10f, 0.92f),  BORDER_ON(1.0f, 0.45f, 0.4f, 1.0f);
const glm::vec4 BUTTON_OFF(0.06f, 0.06f, 0.08f, 0.75f), BORDER_OFF(0.45f, 0.45f, 0.5f, 0.9f);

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

Hud::Hud() {
    m_shader = std::make_unique<Shader>("shaders/hud.vert", "shaders/hud.frag");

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
    const Vertex topLeft{{x, y}, c}, topRight{{x + w, y}, c};
    const Vertex bottomRight{{x + w, y + h}, c}, bottomLeft{{x, y + h}, c};
    m_verts.insert(m_verts.end(), {topLeft, topRight, bottomRight, topLeft, bottomRight, bottomLeft});
}

float Hud::textWidth(const std::string& s, float scale) const {
    std::string copy = s;
    return stb_easy_font_width(copy.data()) * scale;
}

void Hud::text(float x, float y, const std::string& s, float scale, const glm::vec4& color) {
    struct EasyVert { float x, y, z; unsigned char c[4]; };
    static EasyVert buf[8192];
    std::string copy = s;
    const int quads = stb_easy_font_print(0, 0, copy.data(), nullptr, buf, sizeof(buf));

    for (int q = 0; q < quads; ++q) {
        const EasyVert& topLeft = buf[q * 4];
        const EasyVert& bottomRight = buf[q * 4 + 2];
        rect(x + topLeft.x * scale, y + topLeft.y * scale,
             (bottomRight.x - topLeft.x) * scale, (bottomRight.y - topLeft.y) * scale, color);
    }
}

Hud::Rect Hud::buttonRect(int i, int winW) const {
    float x = winW - MARGIN;
    for (int b = 3; b >= 0; --b) {
        const float w = textWidth(BUTTON_LABELS[b], BUTTON_TEXT) + 2 * BUTTON_PAD;
        x -= w;
        if (b == i) return {x, MARGIN, w, BUTTON_H};
        x -= BUTTON_GAP;
    }
    return {};
}

Hud::Button Hud::buttonAt(double x, double y, int winW, int) const {
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, winW);
        if (x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h)
            return (Button)i;
    }
    return None;
}

void Hud::draw(int winW, int winH, const HudState& st) {
    if (winW <= 0 || winH <= 0 || !m_shader->valid()) return;
    m_verts.clear();

    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, winW);
        const bool on = isActive(i, st.mode);
        const glm::vec4 border = on ? BORDER_ON : BORDER_OFF;
        rect(r.x, r.y, r.w, r.h, on ? BUTTON_ON : BUTTON_OFF);
        rect(r.x, r.y, r.w, 2, border);
        rect(r.x, r.y + r.h - 2, r.w, 2, border);
        rect(r.x, r.y, 2, r.h, border);
        rect(r.x + r.w - 2, r.y, 2, r.h, border);
        text(r.x + BUTTON_PAD, r.y + (r.h - GLYPH_H * BUTTON_TEXT) / 2, BUTTON_LABELS[i], BUTTON_TEXT, WHITE);
    }

    text(MARGIN, MARGIN, st.sceneName, 2.6f, WHITE);
    text(MARGIN, MARGIN + 30, std::string("VIEW: ") + modeName(st.mode), 1.5f, GREY);
    if (st.horror) text(MARGIN, MARGIN + 52, "HORROR MODE", 1.8f, RED);

    if (!st.prompt.empty() && !st.busy) {
        const float w = textWidth(st.prompt, 2.0f) + 32;
        const float h = GLYPH_H * 2.0f + 20;
        const float x = (winW - w) / 2;
        const float y = winH - 90.0f;
        rect(x, y, w, h, PROMPT_BOX);
        text(x + 16, y + 10, st.prompt, 2.0f, WHITE);
    }

    text(MARGIN, winH - MARGIN - GLYPH_H * 1.3f,
         "WASD move   ARROWS look   E interact   1/2 rooms   F1-F4 views   L light   H horror   ESC quit",
         1.3f, HELP_COLOR);

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_shader->use();
    m_shader->setMat4("u_Projection", glm::ortho(0.0f, (float)winW, (float)winH, 0.0f));
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m_verts.size() * sizeof(Vertex), m_verts.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)m_verts.size());
    glBindVertexArray(0);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}
