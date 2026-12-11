#pragma once
#include <memory>
#include "model.h"
#include "camera.h"
#include "app/Scene.h"
#include "app/Transform.h"
#include "app/LivingInteractables.h"

class LivingScene : public Scene {
public:
    const char* name() const override { return "The Living Room"; }

    void load() override;
    void update(float dt, GameContext& ctx) override;
    void draw(const Shader& lit) override;
    void setHorror(bool on, GameContext& ctx) override;

private:
    void setupLights();
    void setupInteractables();

    std::unique_ptr<Model> floor, wallBack, wallFront, wallLeft, wallRight, ceiling;
    std::unique_ptr<Model> chairModel, clockModel, statueModel, portraitModel;
    std::unique_ptr<Model> chandelierModel, tableModel, sofaModel, cabinetModel;

    Transform chandelierBase, chandelierTransform;
    Transform tableTransform, sofaTransform, cabinetTransform;

    RockingChair chair;
    GrandfatherClock clock;
    GothicStatue statue;
    BloodPortrait portrait;

    CameraMode camMode = CameraMode::FirstPerson;
    glm::vec3 camPos{0.0f};
    bool horror = false;
    float horrorTime = 0.0f;
};
