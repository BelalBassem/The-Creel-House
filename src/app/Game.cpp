#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#undef STB_IMAGE_IMPLEMENTATION

#include "app/Game.h"
#include "app/Audio.h"

#include <algorithm>
#include <filesystem>
#include <iostream>

const int width = 1280;
const int height = 720;

bool Game::init()
{
    if (!glfwInit())
        return false;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    window = glfwCreateWindow(width, height, "Haunted House", nullptr, nullptr);
    if (!window)
    {
        return false;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseCallback);

    basic.load("shaders/basic.vert", "shaders/basic.frag");
    if (!basic.valid())
        return false;
    sceneShader = &basic;
    if (std::filesystem::exists("shaders/lit.vert") && std::filesystem::exists("shaders/lit.frag"))
    {
        lit.load("shaders/lit.vert", "shaders/lit.frag");
        if (lit.valid())
            sceneShader = &lit;
    }

    player.load();
    hud.init();
    context.camera = &camera;
    context.player = &player;
    if (audio.init()) {
        context.audio = &audio;
    } else {
        context.audio = nullptr;
    }

    scenes.start(context);
    return true;
}

Game::~Game()
{
    scenes.clear();
    hud.clear();
    player.clear();
    lit.clear();
    basic.clear();
    if (window)
        glfwDestroyWindow(window);
    glfwTerminate();
}

void Game::run()
{
    double lastFrame = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        double currentFrame = glfwGetTime();
        float deltaTime = std::min<float>(currentFrame - lastFrame, 0.1);
        lastFrame = currentFrame;
        context.time = (float)currentFrame;

        glfwPollEvents();
        frame(deltaTime);
        render();
        glfwSwapBuffers(window);
    }
}

void Game::frame(float dt)
{

    const glm::vec3 before = player.position;

    if (!interaction.busy()) {
        player.processInput(window, dt, scenes.getWalkArea());
        if (context.audio && player.hitBoundary) {
            context.audio->play("wall");
        }
    }

    const bool walking = player.position != before;
    if (context.audio && walking != playerWalking) {
        context.audio->loop("footsteps", walking);
    }
    playerWalking = walking;

    camera.follow(player, dt);
    interaction.update(dt, camera);
    scenes.update(dt, context);

    scenes.getLights().update(dt);
}

void Game::render()
{
    int fbW = 0, fbH = 0, winW = 0, winH = 0;
    glfwGetFramebufferSize(window, &fbW, &fbH);
    glfwGetWindowSize(window, &winW, &winH);
    if (fbW == 0 || fbH == 0)
        return;

    glViewport(0, 0, fbW, fbH);
    glClearColor(0.015, 0.015, 0.03, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const Shader &shader = *sceneShader;
    shader.use();
    shader.setMat4("u_View", camera.view());
    shader.setMat4("u_Projection", camera.projection((float)fbW / fbH));
    shader.setVec3("u_ViewPos", camera.position());
    shader.setVec3("u_Tint", glm::vec3(1.0));
    shader.setVec3("u_Emissive", glm::vec3(0.0));
    scenes.getLights().upload(shader);
    scenes.draw(shader, camera.mode());
    player.draw(shader);

    HudState hudState;
    hudState.sceneName = scenes.name();
    hudState.mode = camera.mode();
    hudState.horror = context.horror;
    hudState.busy = interaction.busy();
    if (Interactable *nearby = interaction.nearby(player, scenes.getInteractables()))
        hudState.message = "Press E to inspect " + nearby->name;
    hud.draw(winW, winH, hudState);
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
    switch (key)
    {
    case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, GLFW_TRUE); break;
    case GLFW_KEY_1:      scenes.switchTo(0, context); break;
    case GLFW_KEY_2:      scenes.switchTo(1, context); break;
    case GLFW_KEY_F1:     setView(CameraMode::Top); break;
    case GLFW_KEY_F2:     setView(CameraMode::Front); break;
    case GLFW_KEY_F3:     setView(CameraMode::Side); break;
    case GLFW_KEY_L:      scenes.getLights().cycleSpotIntensity(); break;
    case GLFW_KEY_E:
        if (!interaction.busy())
            interaction.tryInteract(player, camera, scenes.getInteractables());
        break;
    case GLFW_KEY_F4:
        camera.togglePerspective();
        if (context.audio)
            context.audio->play("camera");
        break;
    case GLFW_KEY_H:
        context.horror = !context.horror;
        scenes.setHorror(context.horror, context);
        break;
    }
}

void Game::onClick(double x, double y)
{
    int winW = 0, winH = 0;
    glfwGetWindowSize(window, &winW, &winH);
    Hud::Button button = hud.buttonAt(x, y, winW, winH);
    if (button != Hud::None)
        onKey(GLFW_KEY_F1 + button);
}

void Game::setView(CameraMode m)
{
    if (camera.mode() == m)
        return;
    camera.frameScene(scenes.getRoomBox());
    camera.setMode(m);
    if (context.audio)
        context.audio->play("camera");
}
