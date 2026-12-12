#pragma once
#include "model.h"
#include "camera.h"
#include <vector>
#include "app/AABB.h"
#include "app/GameContext.h"
#include "app/Lights.h"
#include "app/Transform.h"
#include "app/LivingInteractables.h"

class LivingScene {
public:
    const char* name() const { 
        return "The Living Room"; 
    }

    void load();
    void clear();
    void update(float dt, GameContext& context);
    void draw(const Shader& lit);
    void setHorror(bool on, GameContext& context);

    AABB walkArea;
    AABB roomBox;
    glm::vec3 spawnPosition = {0.0, 0.0, 0.0};
    float spawnAngle = 0;
    LightSetup lights;
    std::vector<Interactable*> interactables;

private:
    void setupLights();
    void setupInteractables();

    Model floor, wallBack, wallFront, wallLeft, wallRight, ceiling;
    Model chairModel, clockModel, statueModel, portraitModel;
    Model chandelierModel, tableModel, sofaModel, cabinetModel;

    Transform chandelierBase, chandelierTransform;
    Transform tableTransform, sofaTransform, cabinetTransform;

    RockingChair chair;
    GrandfatherClock clock;
    GothicStatue statue;
    BloodPortrait portrait;

    CameraMode camMode = CameraMode::FirstPerson;
    glm::vec3 camPos{0.0};
    bool horror = false;
    float horrorTime = 0.0;
};
