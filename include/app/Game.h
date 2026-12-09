#pragma once
#include <memory>
#include "app/GL.h"
#include "app/GameContext.h"
#include "app/Hud.h"
#include "app/SceneManager.h"
#include "app/Shader.h"
#include "app/bridge/Audio.h"
#include "app/bridge/Camera.h"
#include "app/bridge/InteractionSystem.h"
#include "app/bridge/Player.h"

class Game {
public:
    bool init();
    void run();
    ~Game();

    void runSelfTest(const std::string& dir);

private:
    void saveFrame(const std::string& path);
    void frame(float dt);
    void render();
    void onKey(int key);
    void onClick(double x, double y);
    void setView(CameraMode m);
    void togglePerspective();
    void switchScene(int index);
    void toggleHorror();

    static void keyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);
    static void mouseCallback(GLFWwindow* w, int button, int action, int mods);

    GLFWwindow* m_window = nullptr;

    std::unique_ptr<Shader> m_basic, m_lit;
    const Shader* m_sceneShader = nullptr;

    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Player> m_player;
    std::unique_ptr<InteractionSystem> m_interaction;
    std::unique_ptr<Audio> m_audio;
    std::unique_ptr<Hud> m_hud;
    SceneManager m_scenes;
    GameContext m_ctx;
};
