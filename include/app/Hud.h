#pragma once
#include <string>
#include "app/GL.h"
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
    void draw(int winW, int winH, const HudState& scene);
    Button buttonAt(double x, double y, int winW, int winH) const;

private:
    struct Rect { float x, y, w, h; };

    void setupRectangle();
    void drawRectangle(float x, float y, float width, float height, float red, float green, float blue, GLuint texture, float alpha = 1);
    void drawText(std::string text, float x, float y, float scale, float red, float green, float blue);
    void drawTextInRectangle(std::string text, float x, float y, float width, float height, float scale, float red, float green, float blue);
    float textWidth(const std::string& s, float scale) const;
    Rect buttonRect(int i, int winW) const;

    GLuint rectangleProgram = 0;
    GLuint rectangleVAO = 0;
    GLuint rectangleVBO = 0;
    int g_screenWidth = 0;
    int g_screenHeight = 0;
};
