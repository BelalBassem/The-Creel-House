#include "app/SceneManager.h"
#include "app/Audio.h"
#include "camera.h"
#include "app/Player.h"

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
    if (ctx.horror) {
        old.setHorror(false, ctx);
        ctx.horror = false;
    }
    old.onExit(ctx);
    if (ctx.audio) {
        ctx.audio->loop(m_current == 0 ? "living_background" : "attic_background", false);
    }

    m_current = index;
    enter(ctx);

    if (ctx.audio) {
        ctx.audio->play(m_current == 0 ? "scene_1" : "scene2");
    }
    return true;
}

void SceneManager::enter(GameContext& ctx) {
    Scene& s = current();

    if (ctx.player) {
        ctx.player->position = s.spawnPos;
        ctx.player->yawDeg = s.spawnYawDeg;
        ctx.player->pitchDeg = 0.0;
    }
    if (ctx.camera) ctx.camera->frameScene(s.roomBox);

    s.onEnter(ctx);
    if (ctx.audio) {
        ctx.audio->loop(m_current == 0 ? "living_background" : "attic_background", true);
    }
    std::cout << "[SceneManager] entered " << s.name() << std::endl;
}
