#pragma once
#include "app/LivingScene.h"
#include "app/AtticScene.h"
#include "camera.h"
class SceneManager {
public:
    void start(GameContext& context);
    bool switchTo(int index, GameContext& context);
    void clear();

    void update(float dt, GameContext& context);
    void draw(const Shader& lit, CameraMode mode);
    void setHorror(bool on, GameContext& context);
    const char* name() const;
    const AABB& getWalkArea() const;
    const AABB& getRoomBox() const;
    LightSetup& getLights();
    const std::vector<Interactable*>& getInteractables() const;

private:
    void enter(GameContext& context);
    LivingScene living;
    AtticScene attic;
    int currentIndex = 0;
};
