#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#undef STB_IMAGE_IMPLEMENTATION

#include "app/Game.h"
#include "app/AtticScene.h"
#include "app/Audio.h"
#include "app/LivingScene.h"

#include <algorithm>
#include <filesystem>
#include <iostream>

const int SCR_WIDTH = 1280;
const int SCR_HEIGHT = 720;

void glfwErrorCallback(int code, const char *msg)
{
    std::cerr << "[GLFW] error " << code << ": " << msg << std::endl;
}

bool Game::init()
{
    glfwSetErrorCallback(glfwErrorCallback);
    if (!glfwInit())
        return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    m_window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Haunted House", nullptr, nullptr);
    if (!m_window)
    {
        std::cerr << "[Game] could not create an OpenGL 4.1 window" << std::endl;
        return false;
    }
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "[Game] GLAD failed to load OpenGL" << std::endl;
        return false;
    }
    std::cout << "[Game] OpenGL " << glGetString(GL_VERSION) << " on " << glGetString(GL_RENDERER) << std::endl;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    glfwSetWindowUserPointer(m_window, this);
    glfwSetKeyCallback(m_window, keyCallback);
    glfwSetMouseButtonCallback(m_window, mouseCallback);

    m_basic = std::make_unique<Shader>("shaders/basic.vert", "shaders/basic.frag");
    if (!m_basic->valid())
        return false;
    m_sceneShader = m_basic.get();

    if (std::filesystem::exists("shaders/lit.vert") && std::filesystem::exists("shaders/lit.frag"))
    {
        m_lit = std::make_unique<Shader>("shaders/lit.vert", "shaders/lit.frag");
        if (m_lit->valid())
            m_sceneShader = m_lit.get();
        else
            std::cerr << "[Game] lit shader failed, falling back to basic" << std::endl;
    }
    std::cout << "[Game] scene shader: " << (m_sceneShader == m_lit.get() ? "lit" : "basic") << std::endl;

    m_camera = std::make_unique<Camera>();
    m_player = std::make_unique<Player>();
    m_interaction = std::make_unique<InteractionSystem>();
    m_hud = std::make_unique<Hud>();
    m_ctx.camera = m_camera.get();
    m_ctx.player = m_player.get();
    audio = std::make_unique<Audio>();
    if (audio->init()) {
        m_ctx.audio = audio.get();
    } else {
        audio.reset();
    }

    m_scenes.add(std::make_unique<LivingScene>());
    m_scenes.add(std::make_unique<AtticScene>());
    m_scenes.start(m_ctx);
    return true;
}

Game::~Game()
{
    m_scenes.clear();
    m_hud.reset();
    m_interaction.reset();
    m_player.reset();
    m_camera.reset();
    m_lit.reset();
    m_basic.reset();
    if (m_window)
        glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Game::run()
{
    double lastFrame = glfwGetTime();

    while (!glfwWindowShouldClose(m_window))
    {
        double currentFrame = glfwGetTime();
        float deltaTime = std::min<float>(currentFrame - lastFrame, 0.1);
        lastFrame = currentFrame;
        m_ctx.time = (float)currentFrame;

        glfwPollEvents();
        frame(deltaTime);
        render();
        glfwSwapBuffers(m_window);
    }
}

void Game::frame(float dt)
{
    Scene &scene = m_scenes.current();

    const glm::vec3 before = m_player->position;

    if (!m_interaction->busy()) {
        m_player->processInput(m_window, dt, scene.walkArea);
        if (m_ctx.audio && m_player->hitBoundary) {
            m_ctx.audio->play("wall");
        }
    }

    const bool walking = m_player->position != before;
    if (m_ctx.audio && walking != playerWalking) {
        m_ctx.audio->loop("footsteps", walking);
    }
    playerWalking = walking;

    m_camera->follow(*m_player, dt);
    m_interaction->update(dt, *m_camera);
    scene.update(dt, m_ctx);

    scene.lights.spot.position = m_camera->position();
    scene.lights.spot.direction = m_camera->front();
    scene.lights.update(dt);
}

void Game::render()
{
    int fbW = 0, fbH = 0, winW = 0, winH = 0;
    glfwGetFramebufferSize(m_window, &fbW, &fbH);
    glfwGetWindowSize(m_window, &winW, &winH);
    if (fbW == 0 || fbH == 0)
        return;

    glViewport(0, 0, fbW, fbH);
    glClearColor(0.015, 0.015, 0.03, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Scene &scene = m_scenes.current();
    const Shader &shader = *m_sceneShader;
    shader.use();
    shader.setMat4("u_View", m_camera->view());
    shader.setMat4("u_Projection", m_camera->projection((float)fbW / fbH));
    shader.setVec3("u_ViewPos", m_camera->position());
    shader.setVec3("u_Tint", glm::vec3(1.0));
    shader.setVec3("u_Emissive", glm::vec3(0.0));
    scene.lights.upload(shader);
    scene.draw(shader);
    m_player->draw(shader);

    HudState hud;
    hud.sceneName = scene.name();
    hud.mode = m_camera->mode();
    hud.horror = m_ctx.horror;
    hud.busy = m_interaction->busy();
    if (Interactable *nearby = m_interaction->nearby(*m_player, scene))
        hud.prompt = "Press E to inspect " + nearby->name;
    m_hud->draw(winW, winH, hud);
}

void Game::keyCallback(GLFWwindow *w, int key, int, int action, int)
{
    if (action == GLFW_PRESS)
        ((Game *)glfwGetWindowUserPointer(w))->onKey(key);
}

void Game::mouseCallback(GLFWwindow *w, int button, int action, int)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS)
        return;
    double x = 0, y = 0;
    glfwGetCursorPos(w, &x, &y);
    ((Game *)glfwGetWindowUserPointer(w))->onClick(x, y);
}

void Game::onKey(int key)
{
    Scene &scene = m_scenes.current();
    switch (key)
    {
    case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(m_window, GLFW_TRUE); break;
    case GLFW_KEY_1:      m_scenes.switchTo(0, m_ctx); break;
    case GLFW_KEY_2:      m_scenes.switchTo(1, m_ctx); break;
    case GLFW_KEY_F1:     setView(CameraMode::Top); break;
    case GLFW_KEY_F2:     setView(CameraMode::Front); break;
    case GLFW_KEY_F3:     setView(CameraMode::Side); break;
    case GLFW_KEY_L:      scene.lights.cycleIntensity(); break;
    case GLFW_KEY_E:
        if (!m_interaction->busy())
            m_interaction->tryInteract(*m_player, *m_camera, scene);
        break;
    case GLFW_KEY_F4:
        m_camera->togglePerspective();
        if (m_ctx.audio)
            m_ctx.audio->play("camera");
        break;
    case GLFW_KEY_H:
        m_ctx.horror = !m_ctx.horror;
        scene.setHorror(m_ctx.horror, m_ctx);
        break;
    }
}

void Game::onClick(double x, double y)
{
    int winW = 0, winH = 0;
    glfwGetWindowSize(m_window, &winW, &winH);
    Hud::Button button = m_hud->buttonAt(x, y, winW, winH);
    if (button != Hud::None)
        onKey(GLFW_KEY_F1 + button);
}

void Game::setView(CameraMode m)
{
    if (m_camera->mode() == m)
        return;
    m_camera->frameScene(m_scenes.current().roomBox);
    m_camera->setMode(m);
    if (m_ctx.audio)
        m_ctx.audio->play("camera");
}
