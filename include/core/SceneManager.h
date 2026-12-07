#pragma once
#include <memory>
#include <vector>
#include "core/GameContext.h"
#include "core/Scene.h"

// Owns both rooms. Keys 1/2 switch between them at any time.
class SceneManager {
public:
    void add(std::unique_ptr<Scene> scene);   // calls scene->load()

    Scene& current() { return *m_scenes[m_current]; }
    const Scene& current() const { return *m_scenes[m_current]; }
    int currentIndex() const { return m_current; }
    int count() const { return static_cast<int>(m_scenes.size()); }

    // Enters the first scene (spawns the player). Call once after adding scenes.
    void start(GameContext& ctx);

    // Leaves the current scene (horror off, onExit), enters scene `index` (onEnter),
    // puts the player at its spawn point and re-frames Top/Front/Side views.
    // Returns false if `index` is out of range or already current.
    bool switchTo(int index, GameContext& ctx);

    void clear() { m_scenes.clear(); }        // frees GL resources; call before the context dies

private:
    void enter(GameContext& ctx);

    std::vector<std::unique_ptr<Scene>> m_scenes;
    int m_current = 0;
};
