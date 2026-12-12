#include "app/Hud.h"

#include <iostream>
#include "stb_easy_font.h"

namespace {
const char* vertexShaderSource = R"(
#version 410 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
uniform mat4 u_Transform;
out vec3 vertexColor;
out vec2 textureCoordinates;
void main()
{
    gl_Position = u_Transform * vec4(aPos, 1.0);
    vertexColor = aColor;
    textureCoordinates = aPos.xy;
}
)";

const char* fragmentShaderSource = R"(
#version 410 core
in vec3 vertexColor;
in vec2 textureCoordinates;
uniform bool u_UseTexture;
uniform sampler2D u_Texture;
uniform vec4 u_Tint;
out vec4 FragColor;
void main()
{
    FragColor = vec4(vertexColor, 1.0) * u_Tint;
    if (u_UseTexture)
    {
        FragColor *= texture(u_Texture, textureCoordinates);
    }
}
)";

GLuint compileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "[Hud] Shader compilation failed: " << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}
}

const char* modeName(CameraMode m) {
    switch (m) {
    case CameraMode::FirstPerson: return "FIRST PERSON";
    case CameraMode::ThirdPerson: return "THIRD PERSON";
    case CameraMode::Top: return "TOP VIEW";
    case CameraMode::Front: return "FRONT VIEW";
    case CameraMode::Side: return "SIDE VIEW";
    }
    return "";
}

bool isActive(int button, CameraMode m) {
    switch (button) {
    case Hud::Top: return m == CameraMode::Top;
    case Hud::Front: return m == CameraMode::Front;
    case Hud::Side: return m == CameraMode::Side;
    default: return m == CameraMode::FirstPerson || m == CameraMode::ThirdPerson;
    }
}

void Hud::setupRectangle()
{
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    rectangleProgram = glCreateProgram();
    glAttachShader(rectangleProgram, vertexShader);
    glAttachShader(rectangleProgram, fragmentShader);
    glLinkProgram(rectangleProgram);
    float vertex[] = {
        0, 0, 0, 1, 1, 1,
        0, 1, 0, 1, 1, 1,
        1, 1, 0, 1, 1, 1,
        0, 0, 0, 1, 1, 1,
        1, 1, 0, 1, 1, 1,
        1, 0, 0, 1, 1, 1,
    };
    glGenVertexArrays(1, &rectangleVAO);
    glGenBuffers(1, &rectangleVBO);
    glBindVertexArray(rectangleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rectangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex), vertex, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void Hud::drawRectangle(float x, float y, float width, float height, float red, float green, float blue, GLuint texture, float alpha)
{
    if (g_screenWidth <= 0 || g_screenHeight <= 0)
    {
        return;
    }

    float screenWidth = static_cast<float>(g_screenWidth);
    float screenHeight = static_cast<float>(g_screenHeight);
    float transform[] = {
        2 * width / screenWidth, 0, 0, 0,
        0, -2 * height / screenHeight, 0, 0,
        0, 0, 1, 0,
        2 * x / screenWidth - 1,
        1 - 2 * y / screenHeight,
        0, 1};
    glUseProgram(rectangleProgram);
    glUniform1i(glGetUniformLocation(rectangleProgram, "u_UseTexture"), texture != 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glUniform1i(glGetUniformLocation(rectangleProgram, "u_Texture"), 0);
    GLint transformLocation = glGetUniformLocation(rectangleProgram, "u_Transform");
    GLint tintLocation = glGetUniformLocation(rectangleProgram, "u_Tint");
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, transform);
    glUniform4f(tintLocation, red, green, blue, alpha);
    glBindVertexArray(rectangleVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

struct TextVertex
{
    float x, y, z;
    unsigned char color[4];
};

void Hud::drawText(std::string text, float x, float y, float scale, float red, float green, float blue)
{
    if (text.empty() || scale <= 0)
    {
        return;
    }

    TextVertex vertices[4096];
    int quadCount = stb_easy_font_print(0, 0, text.data(), nullptr, vertices, sizeof(vertices));

    for (int i = 0; i < quadCount; i++)
    {
        const TextVertex &topLeft = vertices[i * 4];
        const TextVertex &bottomRight = vertices[i * 4 + 2];
        drawRectangle(x + topLeft.x * scale, y + topLeft.y * scale, (bottomRight.x - topLeft.x) * scale, (bottomRight.y - topLeft.y) * scale, red, green, blue, 0, 1);
    }
}

void Hud::drawTextInRectangle(std::string text, float x, float y, float width, float height, float scale, float red, float green, float blue)
{
    float textWidth = stb_easy_font_width(text.data()) * scale;

    float textHeight = stb_easy_font_height(text.data()) * scale;

    drawText(text, x + (width - textWidth) / 2, y + (height - textHeight) / 2, scale, red, green, blue);
}

void Hud::init()
{
    clear();
    setupRectangle();

    GLint success = 0;
    glGetProgramiv(rectangleProgram, GL_LINK_STATUS, &success);
    GLuint shaders[2];
    GLsizei shaderCount = 0;
    glGetAttachedShaders(rectangleProgram, 2, &shaderCount, shaders);
    for (GLsizei i = 0; i < shaderCount; i++)
    {
        glDetachShader(rectangleProgram, shaders[i]);
        glDeleteShader(shaders[i]);
    }
    if (!success)
    {
        char log[1024];
        glGetProgramInfoLog(rectangleProgram, sizeof(log), nullptr, log);
        clear();
    }
}

void Hud::clear()
{
    if (rectangleVBO)
        glDeleteBuffers(1, &rectangleVBO);
    if (rectangleVAO)
        glDeleteVertexArrays(1, &rectangleVAO);
    if (rectangleProgram)
        glDeleteProgram(rectangleProgram);
    rectangleVBO = 0;
    rectangleVAO = 0;
    rectangleProgram = 0;
    g_screenWidth = 0;
    g_screenHeight = 0;
}

float Hud::textWidth(const std::string& s, float scale) const
{
    std::string copy = s;
    return stb_easy_font_width(copy.data()) * scale;
}

Hud::Rect Hud::buttonRect(int i, int winW) const {
    float x = winW - 16.0;
    for (int b = 3; b >= 0; --b) {
        float w = 0.0;
        switch (b) {
        case Top: w = textWidth("TOP  [F1]", 1.6) + 28.0; break;
        case Front: w = textWidth("FRONT  [F2]", 1.6) + 28.0; break;
        case Side: w = textWidth("SIDE  [F3]", 1.6) + 28.0; break;
        case Perspective: w = textWidth("PERSPECTIVE  [F4]", 1.6) + 28.0; break;
        }
        x -= w;
        if (b == i)
            return {x, 16.0, w, 34.0};
        x -= 8.0;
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

void Hud::draw(int winW, int winH, const HudState& scene)
{
    if (winW <= 0 || winH <= 0 || !rectangleProgram)
        return;
    g_screenWidth = winW;
    g_screenHeight = winH;

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (int i = 0; i < 4; ++i)
    {
        const Rect r = buttonRect(i, winW);
        if (isActive(i, scene.mode))
        {
            drawRectangle(r.x, r.y, r.w, r.h, 0.75, 0.12, 0.10, 0, 0.92);
            drawRectangle(r.x, r.y, r.w, 2, 1.0, 0.45, 0.4, 0, 1.0);
            drawRectangle(r.x, r.y + r.h - 2, r.w, 2, 1.0, 0.45, 0.4, 0, 1.0);
            drawRectangle(r.x, r.y, 2, r.h, 1.0, 0.45, 0.4, 0, 1.0);
            drawRectangle(r.x + r.w - 2, r.y, 2, r.h, 1.0, 0.45, 0.4, 0, 1.0);
        }
        else
        {
            drawRectangle(r.x, r.y, r.w, r.h, 0.06, 0.06, 0.08, 0, 0.75);
            drawRectangle(r.x, r.y, r.w, 2, 0.45, 0.45, 0.5, 0, 0.9);
            drawRectangle(r.x, r.y + r.h - 2, r.w, 2, 0.45, 0.45, 0.5, 0, 0.9);
            drawRectangle(r.x, r.y, 2, r.h, 0.45, 0.45, 0.5, 0, 0.9);
            drawRectangle(r.x + r.w - 2, r.y, 2, r.h, 0.45, 0.45, 0.5, 0, 0.9);
        }
        switch (i)
        {
        case Top:
            drawTextInRectangle("TOP  [F1]", r.x, r.y, r.w, r.h, 1.6, 1.0, 1.0, 1.0);
            break;
        case Front:
            drawTextInRectangle("FRONT  [F2]", r.x, r.y, r.w, r.h, 1.6, 1.0, 1.0, 1.0);
            break;
        case Side:
            drawTextInRectangle("SIDE  [F3]", r.x, r.y, r.w, r.h, 1.6, 1.0, 1.0, 1.0);
            break;
        case Perspective:
            drawTextInRectangle("PERSPECTIVE  [F4]", r.x, r.y, r.w, r.h, 1.6, 1.0, 1.0, 1.0);
            break;
        }
    }

    drawText(scene.sceneName, 16.0, 16.0, 2.6, 1.0, 1.0, 1.0);
    drawText(std::string("VIEW: ") + modeName(scene.mode), 16.0, 46.0, 1.5, 0.75, 0.75, 0.78);
    if (scene.horror)
    {
        drawText("HORROR MODE", 16.0, 68.0, 1.8, 0.95, 0.15, 0.12);
    }

    if (!scene.message.empty() && !scene.busy)
    {
        const float w = textWidth(scene.message, 2.0) + 32;
        const float h = 34.0;
        const float x = (winW - w) / 2;
        const float y = winH - 90.0;
        drawRectangle(x, y, w, h, 0.0, 0.0, 0.0, 0, 0.7);
        drawTextInRectangle(scene.message, x, y, w, h, 2.0, 1.0, 1.0, 1.0);
    }

    drawText("WASD move   ARROWS look   E interact   1/2 rooms   F1-F4 views   L spotlight   H horror   ESC quit", 16.0, winH - 16.0 - 7.0 * 1.3, 1.3, 0.8, 0.8, 0.85);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}
