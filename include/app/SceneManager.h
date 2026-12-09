#pragma once
#include <memory>
#include <vector>
#include "app/GameContext.h"
#include "app/Scene.h"

class SceneManager {
public:
    void add(std::unique_ptr<Scene> scene);

    Scene& current() { return *m_scenes[m_current]; }
    const Scene& current() const { return *m_scenes[m_current]; }
    int currentIndex() const { return m_current; }
    int count() const { return static_cast<int>(m_scenes.size()); }

    void start(GameContext& ctx);

    bool switchTo(int index, GameContext& ctx);

    void clear() { m_scenes.clear(); }

private:
    void enter(GameContext& ctx);

    std::vector<std::unique_ptr<Scene>> m_scenes;
    int m_current = 0;
};
