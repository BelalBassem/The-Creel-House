#pragma once
#include <memory>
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

    GLFWwindow* m_window = nullptr;

    std::unique_ptr<Shader> m_basic, m_lit;
    const Shader* m_sceneShader = nullptr;

    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Player> m_player;
    std::unique_ptr<InteractionSystem> m_interaction;
    std::unique_ptr<Hud> m_hud;
    std::unique_ptr<Audio> audio;
    SceneManager m_scenes;
    GameContext m_ctx;
    bool playerWalking = false;
};
