#pragma once
#include <memory>
#include "core/GL.h"
#include "core/GameContext.h"
#include "core/Hud.h"
#include "core/SceneManager.h"
#include "core/Shader.h"
#include "core/bridge/Audio.h"
#include "core/bridge/Camera.h"
#include "core/bridge/InteractionSystem.h"
#include "core/bridge/Player.h"

// Window, game loop and key dispatch. Owns every subsystem.
//
// Frame order (README §5.3):
//   input -> player -> camera follow -> interaction -> scene update
//   -> flashlight from camera -> lights.update -> lights.upload -> scene draw -> player draw -> HUD
class Game {
public:
    bool init();      // window, GL, shaders, subsystems, scenes. false = fatal error (already printed)
    void run();       // until the window closes
    ~Game();

    // `HauntedHouse --selftest <dir>`: plays a scripted tour (walk, interact, every view,
    // horror, scene switch), saves one .ppm screenshot per step into <dir>, then exits.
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

    std::unique_ptr<Shader> m_basic, m_lit;   // m_lit is null until shaders/lit.* exist
    const Shader* m_sceneShader = nullptr;    // lit if available, else basic

    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Player> m_player;
    std::unique_ptr<InteractionSystem> m_interaction;
    std::unique_ptr<Audio> m_audio;
    std::unique_ptr<Hud> m_hud;
    SceneManager m_scenes;
    GameContext m_ctx;
};
