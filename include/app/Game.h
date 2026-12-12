#pragma once
#include "app/GL.h"
#include "app/GameContext.h"
#include "app/Hud.h"
#include "app/SceneManager.h"
#include "shader.h"
#include "camera.h"
#include "app/InteractionSystem.h"
#include "app/Player.h"
#include "app/Audio.h"

class Game {
public:
    bool init();
    void run();
    ~Game();

private:
    void frame(float dt);
    void render();
    static void keyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);
    static void mouseCallback(GLFWwindow* w, int button, int action, int mods);
    void onKey(int key);
    void onClick(double x, double y);
    void setView(CameraMode m);
    GLFWwindow* window = nullptr;
    Shader basic, lit;
    const Shader* sceneShader = nullptr;
    Camera camera;
    Player player;
    InteractionSystem interaction;
    Hud hud;
    Audio audio;
    SceneManager scenes;
    GameContext context;
    bool playerWalking = false;
};
