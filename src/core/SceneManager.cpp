#include "core/SceneManager.h"
#include "core/bridge/Audio.h"
#include "core/bridge/Camera.h"
#include "core/bridge/Player.h"

#include <iostream>

void SceneManager::add(std::unique_ptr<Scene> scene) {
    std::cout << "[SceneManager] loading " << scene->name() << std::endl;
    scene->load();
    m_scenes.push_back(std::move(scene));
}

void SceneManager::start(GameContext& ctx) {
    if (m_scenes.empty()) return;
    m_current = 0;
    enter(ctx);
}

bool SceneManager::switchTo(int index, GameContext& ctx) {
    if (index < 0 || index >= count() || index == m_current) return false;

    Scene& old = current();
    if (ctx.horror) {           // leave the old room in its normal state
        old.setHorror(false, ctx);
        ctx.horror = false;
    }
    old.onExit(ctx);

    m_current = index;
    enter(ctx);
    if (ctx.audio) ctx.audio->play("scene_switch");
    return true;
}

void SceneManager::enter(GameContext& ctx) {
    Scene& s = current();
    if (ctx.player) {
        ctx.player->position = s.spawnPos;
        ctx.player->yawDeg = s.spawnYawDeg;
        ctx.player->pitchDeg = 0.0f;
    }
    if (ctx.camera) ctx.camera->frameScene(s.roomBox);   // keeps Top/Front/Side views correct
    s.onEnter(ctx);
    std::cout << "[SceneManager] entered " << s.name() << std::endl;
}
