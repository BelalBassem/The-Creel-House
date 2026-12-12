#include "app/LivingScene.h"
#include "shader.h"
#include "app/Audio.h"

#include <cmath>

void LivingScene::load() {
    roomBox = {{-5.5, 0.0, -4.5}, {5.5, 3.8, 4.5}};
    walkArea = {{-4.7, 0.0, -3.7}, {4.7, 0.0, 3.7}};
    spawnPos = {0.0, 0.0, 3.3};
    spawnYawDeg = 0.0;

    floor = std::make_unique<Model>("assets/living/room/living_floor.obj");
    wallBack = std::make_unique<Model>("assets/living/room/living_wall_back.obj");
    wallFront = std::make_unique<Model>("assets/living/room/living_wall_front.obj");
    wallLeft = std::make_unique<Model>("assets/living/room/living_wall_left.obj");
    wallRight = std::make_unique<Model>("assets/living/room/living_wall_right.obj");
    ceiling = std::make_unique<Model>("assets/living/room/living_ceiling.obj");

    chairModel = std::make_unique<Model>("assets/living/rocking_chair/rocking_chair.obj");
    clockModel = std::make_unique<Model>("assets/living/grandfather_clock/grandfather_clock.obj");
    statueModel = std::make_unique<Model>("assets/living/gothic_statue/gothic_statue.obj");
    portraitModel = std::make_unique<Model>("assets/living/portrait/portrait.obj");
    chandelierModel = std::make_unique<Model>("assets/living/chandelier/chandelier.obj");
    tableModel = std::make_unique<Model>("assets/living/coffee_table/coffee_table.obj");
    sofaModel = std::make_unique<Model>("assets/living/sofa/sofa.obj");
    cabinetModel = std::make_unique<Model>("assets/living/cabinet/cabinet.obj");

    sofaTransform.position = {0.0, 0.0, -2.5};
    sofaTransform.scale = glm::vec3(1.25);

    tableTransform.position = {0.0, 0.0, -0.5};
    tableTransform.scale = glm::vec3(0.95);

    cabinetTransform.position = {3.5, 0.0, -3.7};
    cabinetTransform.rotationDeg = {0.0, -20.0, 0.0};

    chandelierBase.position = {0.0, 3.8, -0.5};
    chandelierBase.scale = glm::vec3(1.35);
    chandelierTransform = chandelierBase;

    setupInteractables();
    setupLights();
}

void LivingScene::setupInteractables() {
    chair.name = "Rocking Chair";
    chair.model = chairModel.get();
    chair.base.position = {-2.5, -0.10, -0.2};
    chair.base.rotationDeg = {0.0, 70.0, 0.0};
    chair.base.scale = glm::vec3(1.15);
    chair.current = chair.base;
    chair.range = 2.8;
    chair.maxAngleDeg = 45.0;
    chair.focusCamPos = {-0.6, 1.1, 0.6};
    chair.focusCamTarget = {-2.5, 0.55, -0.2};

    clock.name = "Grandfather Clock";
    clock.model = clockModel.get();
    clock.base.position = {-3.5, 0.0, -3.8};
    clock.base.rotationDeg = {0.0, 25.0, 0.0};
    clock.current = clock.base;
    clock.range = 3.0;
    clock.maxAngleDeg = 40.0;
    clock.focusCamPos = {-2.6, 1.25, -1.5};
    clock.focusCamTarget = {-3.5, 1.1, -3.8};

    statue.name = "Gothic Statue";
    statue.model = statueModel.get();
    statue.base.position = {3.1, 0.02, 0.1};
    statue.base.rotationDeg = {0.0, -110.0, 0.0};
    statue.base.scale = glm::vec3(0.85);
    statue.current = statue.base;
    statue.range = 3.2;
    statue.maxAngleDeg = 42.0;
    statue.focusCamPos = {0.9, 1.1, 0.6};
    statue.focusCamTarget = {3.1, 0.85, 0.1};

    portrait.name = "Portrait Painting";
    portrait.model = portraitModel.get();
    portrait.base.position = {0.0, 2.15, -4.46};
    portrait.base.scale = glm::vec3(2.2);
    portrait.current = portrait.base;
    portrait.range = 3.5;
    portrait.maxAngleDeg = 38.0;
    portrait.focusCamPos = {0.0, 2.15, -2.5};
    portrait.focusCamTarget = {0.0, 2.15, -4.46};

    interactables = {&chair, &clock, &statue, &portrait};
}

void LivingScene::setupLights() {
    lights.ambient = 0.09;

    lights.dir.direction = {-0.35, -0.85, -0.40};
    lights.dir.color = {0.55, 0.68, 0.95};
    lights.dir.intensity = 0.45;

    lights.points.clear();
    lights.points.push_back({{0.0, 2.75, -0.5}, {1.00, 0.82, 0.55}, 1.4, 10.5});
    lights.points.push_back({{-2.2, 2.00, -3.2}, {1.00, 0.58, 0.25}, 1.0, 7.5});
    lights.points.push_back({{3.0, 1.70, -1.0}, {1.00, 0.70, 0.40}, 0.9, 7.0});

    lights.spot.color = {1.0, 0.97, 0.90};
    lights.spot.intensity = 2.2;
    lights.spot.innerDeg = 15.0;
    lights.spot.outerDeg = 24.0;
}

void LivingScene::update(float dt, GameContext& ctx) {
    if (ctx.camera) {
        camMode = ctx.camera->mode();
        camPos = ctx.camera->position();
    }

    if (camMode == CameraMode::Top || camMode == CameraMode::Front || camMode == CameraMode::Side)
        lights.dir.intensity = 1.05;
    else
        lights.dir.intensity = 0.45;

    if (!horror) return;

    horrorTime += dt;

    for (Interactable* it : interactables)
        it->horrorIdle(dt);

    float sway = sin(horrorTime * 2.2);
    chandelierTransform.rotationDeg.z = 16.0 * sway;
    lights.points[0].position = {0.55 * sway, 2.75, -0.5};

    if (ctx.camera) {
        float beat = 0.04 + 0.03 * sin(horrorTime * 5.0);
        ctx.camera->setShake(beat, 15.0);
        ctx.camera->setRoll(4.5 * sin(horrorTime * 1.4));
    }
}

void LivingScene::draw(const Shader& lit) {
    glm::mat4 identity(1.0);

    floor->Draw(lit, identity);
    if (camPos.z > roomBox.min.z) wallBack->Draw(lit, identity);
    if (camPos.z < roomBox.max.z) wallFront->Draw(lit, identity);
    if (camPos.x > roomBox.min.x) wallLeft->Draw(lit, identity);
    if (camPos.x < roomBox.max.x) wallRight->Draw(lit, identity);
    if (camPos.y < roomBox.max.y) ceiling->Draw(lit, identity);

    sofaModel->Draw(lit, sofaTransform.matrix());
    tableModel->Draw(lit, tableTransform.matrix());
    cabinetModel->Draw(lit, cabinetTransform.matrix());
    if (camMode != CameraMode::Top)
        chandelierModel->Draw(lit, chandelierTransform.matrix());

    for (const Interactable* it : interactables)
        it->draw(lit);
}

void LivingScene::setHorror(bool on, GameContext& ctx) {
    horror = on;
    horrorTime = 0.0;

    if (on) {
        lights.setDim(0.55);
        lights.setTint({0.82, 1.0, 0.82});
        lights.setFlicker(6.5);
        lights.points[1].color = {0.18, 1.0, 0.30};
        lights.points[2].color = {1.0, 0.12, 0.12};

        if (ctx.camera) {
            ctx.camera->setShake(0.05, 15.0);
            ctx.camera->setRoll(4.0);
            ctx.camera->setFovOffset(-7.0);
        }
        ctx.audio->loop("horror_living", true);
        ctx.audio->loop("living_background" , false);

    } else {
        setupLights();
        lights.setDim(1.0);
        lights.setTint(glm::vec3(1.0));
        lights.setFlicker(0.0);

        chandelierTransform = chandelierBase;
        for (Interactable* it : interactables)
            it->reset();

        if (ctx.camera) {
            ctx.camera->setShake(0.0, 0.0);
            ctx.camera->setRoll(0.0);
            ctx.camera->setFovOffset(0.0);
        }
        ctx.audio->loop("horror_living", false);
        ctx.audio->loop("living_background" , true);
    }
}
