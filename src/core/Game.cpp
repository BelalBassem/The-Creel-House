#include "core/Game.h"
#include "core/bridge/Scenes.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace {
constexpr int kStartWidth = 1280, kStartHeight = 720;

void glfwError(int code, const char* msg) { std::cerr << "[GLFW] error " << code << ": " << msg << std::endl; }
} // namespace

bool Game::init() {
    glfwSetErrorCallback(glfwError);
    if (!glfwInit()) return false;

    // OpenGL 4.1 core: the highest macOS supports (README §4).
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    m_window = glfwCreateWindow(kStartWidth, kStartHeight, "Haunted House", nullptr, nullptr);
    if (!m_window) {
        std::cerr << "[Game] could not create an OpenGL 4.1 window" << std::endl;
        return false;
    }
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "[Game] GLAD failed to load OpenGL" << std::endl;
        return false;
    }
    std::cout << "[Game] OpenGL " << glGetString(GL_VERSION) << " on " << glGetString(GL_RENDERER) << std::endl;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    glfwSetWindowUserPointer(m_window, this);
    glfwSetKeyCallback(m_window, keyCallback);
    glfwSetMouseButtonCallback(m_window, mouseCallback);

    // Shaders: Mazen's lit shader once it exists, the unlit basic one until then.
    m_basic = std::make_unique<Shader>(std::string(SHADER_DIR) + "basic.vert", std::string(SHADER_DIR) + "basic.frag");
    if (!m_basic->valid()) return false;
    m_sceneShader = m_basic.get();
    const std::string litV = std::string(SHADER_DIR) + "lit.vert", litF = std::string(SHADER_DIR) + "lit.frag";
    if (std::filesystem::exists(litV) && std::filesystem::exists(litF)) {
        m_lit = std::make_unique<Shader>(litV, litF);
        if (m_lit->valid()) m_sceneShader = m_lit.get();
        else std::cerr << "[Game] lit shader failed, falling back to basic" << std::endl;
    }
    std::cout << "[Game] scene shader: " << (m_sceneShader == m_lit.get() ? "lit" : "basic") << std::endl;

    // Subsystems (created after the GL context, since some load models).
    m_camera = std::make_unique<Camera>();
    m_player = std::make_unique<Player>();
    m_interaction = std::make_unique<InteractionSystem>();
    m_audio = std::make_unique<Audio>();
    if (!m_audio->init()) std::cerr << "[Game] audio failed to start; continuing without sound" << std::endl;
    m_hud = std::make_unique<Hud>();

    m_ctx.camera = m_camera.get();
    m_ctx.player = m_player.get();
    m_ctx.audio = m_audio.get();

    m_scenes.add(makeParlorScene());
    m_scenes.add(makeNurseryScene());
    m_scenes.start(m_ctx);
    m_audio->loop("ambience", true);
    return true;
}

Game::~Game() {
    // GL objects must be freed while the context still exists.
    m_scenes.clear();
    m_hud.reset();
    m_interaction.reset();
    m_player.reset();
    m_camera.reset();
    m_audio.reset();
    m_lit.reset();
    m_basic.reset();
    if (m_window) glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Game::run() {
    double last = glfwGetTime();
    while (!glfwWindowShouldClose(m_window)) {
        const double now = glfwGetTime();
        const float dt = std::min(static_cast<float>(now - last), 0.1f);   // no huge jumps after a stall
        last = now;
        m_ctx.time = static_cast<float>(now);

        glfwPollEvents();   // fires keyCallback / mouseCallback for one-shot keys
        frame(dt);
        render();
        glfwSwapBuffers(m_window);
    }
}

void Game::saveFrame(const std::string& path) {
    int w = 0, h = 0;
    glfwGetFramebufferSize(m_window, &w, &h);
    std::vector<unsigned char> px(static_cast<size_t>(w) * h * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadBuffer(GL_BACK);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, px.data());
    std::ofstream f(path, std::ios::binary);
    f << "P6\n" << w << " " << h << "\n255\n";
    for (int y = h - 1; y >= 0; --y) f.write(reinterpret_cast<const char*>(&px[static_cast<size_t>(y) * w * 3]), w * 3);
    std::cout << "[SelfTest] saved " << path << std::endl;
}

void Game::runSelfTest(const std::string& dir) {
    std::filesystem::create_directories(dir);
    int shot = 0;
    auto step = [&](const std::string& name, int frames) {
        for (int i = 0; i < frames; ++i) {
            m_ctx.time += 1.0f / 60.0f;
            glfwPollEvents();
            frame(1.0f / 60.0f);
            render();
            if (i + 1 < frames) glfwSwapBuffers(m_window);
        }
        char prefix[8];
        std::snprintf(prefix, sizeof(prefix), "%02d_", ++shot);
        saveFrame(dir + "/" + prefix + name + ".ppm");
        glfwSwapBuffers(m_window);
    };
    auto clickButton = [&](Hud::Button b) {   // finds the button on screen, then clicks it like a mouse would
        int winW = 0, winH = 0;
        glfwGetWindowSize(m_window, &winW, &winH);
        for (int x = winW - 1; x >= 0; --x)
            if (m_hud->buttonAt(x, 33, winW, winH) == b) { onClick(x - 5, 33); return; }
    };

    step("spawn_first_person", 5);
    if (!m_scenes.current().interactables.empty()) {   // stand in front of an interactable
        Interactable* it = m_scenes.current().interactables[0];
        m_player->position = it->current.position + glm::vec3(0.0f, 0.0f, 1.8f);
        m_player->yawDeg = 0.0f;
        m_player->pitchDeg = -20.0f;
    }
    step("press_e_prompt", 5);
    onKey(GLFW_KEY_E);
    step("interacting", 70);
    step("interaction_done", 150);
    onKey(GLFW_KEY_F4);
    step("third_person", 5);
    onKey(GLFW_KEY_F1);
    step("top_view", 5);
    clickButton(Hud::Front);
    step("front_view_clicked", 5);
    onKey(GLFW_KEY_F3);
    step("side_view", 5);
    clickButton(Hud::Perspective);
    step("back_to_navigation_clicked", 5);
    onKey(GLFW_KEY_H);
    step("horror_on", 60);
    onKey(GLFW_KEY_L);
    onKey(GLFW_KEY_2);
    step("scene_2", 5);
    onKey(GLFW_KEY_1);
    step("back_to_scene_1", 5);
}

void Game::frame(float dt) {
    Scene& scene = m_scenes.current();

    if (!m_interaction->busy()) m_player->processInput(m_window, dt, scene.walkArea);   // WASD + arrows
    m_camera->follow(*m_player, dt);
    m_interaction->update(dt, *m_camera);   // may take over the camera (fly-to)
    scene.update(dt, m_ctx);

    // The flashlight follows the camera.
    scene.lights.spot.position = m_camera->position();
    scene.lights.spot.direction = m_camera->front();
    scene.lights.update(dt);
}

void Game::render() {
    int fbW = 0, fbH = 0, winW = 0, winH = 0;
    glfwGetFramebufferSize(m_window, &fbW, &fbH);
    glfwGetWindowSize(m_window, &winW, &winH);
    if (fbW == 0 || fbH == 0) return;   // minimised

    glViewport(0, 0, fbW, fbH);
    glClearColor(0.015f, 0.015f, 0.03f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Scene& scene = m_scenes.current();
    const Shader& lit = *m_sceneShader;
    lit.use();
    lit.setMat4("u_View", m_camera->view());
    lit.setMat4("u_Projection", m_camera->projection(static_cast<float>(fbW) / fbH));
    lit.setVec3("u_ViewPos", m_camera->position());
    lit.setVec3("u_Tint", glm::vec3(1.0f));
    lit.setVec3("u_Emissive", glm::vec3(0.0f));
    scene.lights.upload(lit);
    scene.draw(lit);
    m_player->draw(lit);

    HudState hud;
    hud.sceneName = scene.name();
    hud.mode = m_camera->mode();
    hud.horror = m_ctx.horror;
    hud.busy = m_interaction->busy();
    if (Interactable* near = m_interaction->nearby(*m_player, scene))
        hud.prompt = "Press E to inspect " + near->name;
    m_hud->draw(winW, winH, hud);
}

// ---- input -------------------------------------------------------------------------------

void Game::keyCallback(GLFWwindow* w, int key, int, int action, int) {
    if (action != GLFW_PRESS) return;   // one-shot keys only; held keys are polled by Player
    static_cast<Game*>(glfwGetWindowUserPointer(w))->onKey(key);
}

void Game::mouseCallback(GLFWwindow* w, int button, int action, int) {
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;
    double x = 0, y = 0;
    glfwGetCursorPos(w, &x, &y);
    static_cast<Game*>(glfwGetWindowUserPointer(w))->onClick(x, y);
}

void Game::onKey(int key) {
    Scene& scene = m_scenes.current();
    switch (key) {
    case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(m_window, GLFW_TRUE); break;
    case GLFW_KEY_1:      switchScene(0); break;
    case GLFW_KEY_2:      switchScene(1); break;
    case GLFW_KEY_E:
        if (!m_interaction->busy()) m_interaction->tryInteract(*m_player, *m_camera, scene);
        break;
    case GLFW_KEY_F1:     setView(CameraMode::Top); break;
    case GLFW_KEY_F2:     setView(CameraMode::Front); break;
    case GLFW_KEY_F3:     setView(CameraMode::Side); break;
    case GLFW_KEY_F4:     togglePerspective(); break;
    case GLFW_KEY_H:      toggleHorror(); break;
    case GLFW_KEY_L:      scene.lights.cycleIntensity(); break;
    default: break;
    }
}

void Game::onClick(double x, double y) {
    int winW = 0, winH = 0;
    glfwGetWindowSize(m_window, &winW, &winH);
    switch (m_hud->buttonAt(x, y, winW, winH)) {
    case Hud::Top:         setView(CameraMode::Top); break;
    case Hud::Front:       setView(CameraMode::Front); break;
    case Hud::Side:        setView(CameraMode::Side); break;
    case Hud::Perspective: togglePerspective(); break;
    case Hud::None:        break;
    }
}

void Game::setView(CameraMode m) {
    if (m_camera->mode() == m) return;
    m_camera->frameScene(m_scenes.current().roomBox);
    m_camera->setMode(m);
    m_audio->play("view_change");
}

void Game::togglePerspective() {
    m_camera->togglePerspective();
    m_audio->play("view_change");
}

void Game::switchScene(int index) {
    m_scenes.switchTo(index, m_ctx);
}

void Game::toggleHorror() {
    m_ctx.horror = !m_ctx.horror;
    m_scenes.current().setHorror(m_ctx.horror, m_ctx);
}
