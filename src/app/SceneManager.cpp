#include "app/SceneManager.h"
#include "app/Audio.h"
#include "camera.h"
#include "app/Player.h"
#include <iostream>

void SceneManager::start(GameContext& context) {
    living.load();
    attic.load();
    currentIndex = 0;
    enter(context);
}

void SceneManager::clear() {
    living.clear();
    attic.clear();
}

void SceneManager::update(float dt, GameContext& context) {
    if (currentIndex == 0)
        living.update(dt, context);
    else
        attic.update(dt, context);
}

void SceneManager::draw(const Shader& lit, CameraMode camera) {
    if (currentIndex == 0)
        living.draw(lit);
    else
        attic.draw(lit, camera);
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
    if (index < 0 || index >= 2 || index == currentIndex)
        return false;

    if (context.horror) {
        setHorror(false, context);
        context.horror = false;
    }
    if (context.audio) {
        if (currentIndex == 0) {
            context.audio->loop("living_background", false);
        } else {
            context.audio->loop("attic_background", false);
        }
    }

    currentIndex = index;
    enter(context);

    if (context.audio) {
        if (currentIndex == 0) {
            context.audio->play("scene_1");
        } else {
            context.audio->play("scene2");
        }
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
    if (context.camera) 
        context.camera->frameScene(getRoomBox());
    if (context.audio) {
        if (currentIndex == 0) {
            context.audio->loop("living_background", true);
        } else {
            context.audio->loop("attic_background", true);
        }
    }
}
