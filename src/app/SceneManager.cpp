#include "app/SceneManager.h"
#include "app/Audio.h"
#include "camera.h"
#include "app/Player.h"

#include <iostream>

void SceneManager::start(GameContext& context) {
    std::cout << "[SceneManager] loading " << living.name() << std::endl;
    living.load();
    std::cout << "[SceneManager] loading " << attic.name() << std::endl;
    attic.load();
    currentIndex = 0;
    enter(context);
}

void SceneManager::clear() {
    // Release the models while the OpenGL context is still available.
    living.clear();
    attic.clear();
}

void SceneManager::update(float dt, GameContext& context) {
    if (currentIndex == 0)
        living.update(dt, context);
    else
        attic.update(dt, context);
}

void SceneManager::draw(const Shader& lit) {
    if (currentIndex == 0)
        living.draw(lit);
    else
        attic.draw(lit);
}

void SceneManager::setHorror(bool on, GameContext& context) {
    if (currentIndex == 0)
        living.setHorror(on, context);
    else
        attic.setHorror(on, context);
}

const char* SceneManager::name() const {
    if (currentIndex == 0)
        return living.name();
    return attic.name();
}

const AABB& SceneManager::getWalkArea() const {
    if (currentIndex == 0)
        return living.walkArea;
    return attic.walkArea;
}

const AABB& SceneManager::getRoomBox() const {
    if (currentIndex == 0)
        return living.roomBox;
    return attic.roomBox;
}

LightSetup& SceneManager::getLights() {
    if (currentIndex == 0)
        return living.lights;
    return attic.lights;
}

const std::vector<Interactable*>& SceneManager::getInteractables() const {
    if (currentIndex == 0)
        return living.interactables;
    return attic.interactables;
}

bool SceneManager::switchTo(int index, GameContext& context) {
    if (index < 0 || index >= 2 || index == currentIndex) return false;

    if (context.horror) {
        setHorror(false, context);
        context.horror = false;
    }
    if (context.audio) {
        context.audio->loop(currentIndex == 0 ? "living_background" : "attic_background", false);
    }

    currentIndex = index;
    enter(context);

    if (context.audio) {
        context.audio->play(currentIndex == 0 ? "scene_1" : "scene2");
    }
    return true;
}

void SceneManager::enter(GameContext& context) {
    if (context.player) {
        if (currentIndex == 0) {
            context.player->position = living.spawnPosition;
            context.player->yawDeg = living.spawnAngle;
        } else {
            context.player->position = attic.spawnPosition;
            context.player->yawDeg = attic.spawnAngle;
        }
        context.player->pitchDeg = 0.0;
    }
    if (context.camera) context.camera->frameScene(getRoomBox());
    if (context.audio) {
        context.audio->loop(currentIndex == 0 ? "living_background" : "attic_background", true);
    }
    std::cout << "[SceneManager] entered " << name() << std::endl;
}
