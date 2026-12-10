#include "app/LivingScene.h"
#include "shader.h"
#include "app/Audio.h"

#include <cmath>

void LivingScene::load() {
    roomBox = {{-5.5f, 0.0f, -4.5f}, {5.5f, 3.8f, 4.5f}};
    walkArea = {{-4.7f, 0.0f, -3.7f}, {4.7f, 0.0f, 3.7f}};
    spawnPos = {0.0f, 0.0f, 3.3f};
    spawnYawDeg = 0.0f;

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

    sofaTransform.position = {0.0f, 0.0f, -2.5f};
    sofaTransform.scale = glm::vec3(1.25f);

    tableTransform.position = {0.0f, 0.0f, -0.5f};
    tableTransform.scale = glm::vec3(0.95f);

    cabinetTransform.position = {3.5f, 0.0f, -3.7f};
    cabinetTransform.rotationDeg = {0.0f, -20.0f, 0.0f};

    chandelierBase.position = {0.0f, 3.8f, -0.5f};
    chandelierBase.scale = glm::vec3(1.35f);
    chandelierTransform = chandelierBase;

    setupInteractables();
    setupLights();
}

void LivingScene::setupInteractables() {
    chair.name = "Rocking Chair";
    chair.model = chairModel.get();
    chair.base.position = {-2.5f, -0.10f, -0.2f};
    chair.base.rotationDeg = {0.0f, 70.0f, 0.0f};
    chair.base.scale = glm::vec3(1.15f);
    chair.current = chair.base;
    chair.range = 2.8f;
    chair.maxAngleDeg = 45.0f;
    chair.focusCamPos = {-0.6f, 1.1f, 0.6f};
    chair.focusCamTarget = {-2.5f, 0.55f, -0.2f};

    clock.name = "Grandfather Clock";
    clock.model = clockModel.get();
    clock.base.position = {-3.5f, 0.0f, -3.8f};
    clock.base.rotationDeg = {0.0f, 25.0f, 0.0f};
    clock.current = clock.base;
    clock.range = 3.0f;
    clock.maxAngleDeg = 40.0f;
    clock.focusCamPos = {-2.6f, 1.25f, -1.5f};
    clock.focusCamTarget = {-3.5f, 1.1f, -3.8f};

    statue.name = "Gothic Statue";
    statue.model = statueModel.get();
    statue.base.position = {3.1f, 0.02f, 0.1f};
    statue.base.rotationDeg = {0.0f, -110.0f, 0.0f};
    statue.base.scale = glm::vec3(0.85f);
    statue.current = statue.base;
    statue.range = 3.2f;
    statue.maxAngleDeg = 42.0f;
    statue.focusCamPos = {0.9f, 1.1f, 0.6f};
    statue.focusCamTarget = {3.1f, 0.85f, 0.1f};

    portrait.name = "Portrait Painting";
    portrait.model = portraitModel.get();
    portrait.base.position = {0.0f, 2.15f, -4.46f};
    portrait.base.scale = glm::vec3(2.2f);
    portrait.current = portrait.base;
    portrait.range = 3.5f;
    portrait.maxAngleDeg = 38.0f;
    portrait.focusCamPos = {0.0f, 2.15f, -2.5f};
    portrait.focusCamTarget = {0.0f, 2.15f, -4.46f};

    interactables = {&chair, &clock, &statue, &portrait};
}

void LivingScene::setupLights() {
    lights.ambient = 0.09f;

    lights.dir.direction = {-0.35f, -0.85f, -0.40f};
    lights.dir.color = {0.55f, 0.68f, 0.95f};
    lights.dir.intensity = 0.45f;

    lights.points.clear();
    lights.points.push_back({{0.0f, 2.75f, -0.5f}, {1.00f, 0.82f, 0.55f}, 1.4f, 10.5f});
    lights.points.push_back({{-2.2f, 2.00f, -3.2f}, {1.00f, 0.58f, 0.25f}, 1.0f, 7.5f});
    lights.points.push_back({{3.0f, 1.70f, -1.0f}, {1.00f, 0.70f, 0.40f}, 0.9f, 7.0f});

    lights.spot.color = {1.0f, 0.97f, 0.90f};
    lights.spot.intensity = 2.2f;
    lights.spot.innerDeg = 15.0f;
    lights.spot.outerDeg = 24.0f;
}

void LivingScene::update(float dt, GameContext& ctx) {
    if (ctx.camera) {
        camMode = ctx.camera->mode();
        camPos = ctx.camera->position();
    }

    if (camMode == CameraMode::Top || camMode == CameraMode::Front || camMode == CameraMode::Side)
        lights.dir.intensity = 1.05f;
    else
        lights.dir.intensity = 0.45f;

    if (!horror) return;

    horrorTime += dt;

    for (Interactable* it : interactables)
        it->horrorIdle(dt);

    float sway = sin(horrorTime * 2.2f);
    chandelierTransform.rotationDeg.z = 16.0f * sway;
    lights.points[0].position = {0.55f * sway, 2.75f, -0.5f};

    if (ctx.camera) {
        float beat = 0.04f + 0.03f * sin(horrorTime * 5.0f);
        ctx.camera->setShake(beat, 15.0f);
        ctx.camera->setRoll(4.5f * sin(horrorTime * 1.4f));
    }
}

void LivingScene::draw(const Shader& lit) {
    glm::mat4 identity(1.0f);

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
    horrorTime = 0.0f;

    if (on) {
        lights.setDim(0.55f);
        lights.setTint({0.82f, 1.0f, 0.82f});
        lights.setFlicker(6.5f);
        lights.points[1].color = {0.18f, 1.0f, 0.30f};
        lights.points[2].color = {1.0f, 0.12f, 0.12f};

        if (ctx.camera) {
            ctx.camera->setShake(0.05f, 15.0f);
            ctx.camera->setRoll(4.0f);
            ctx.camera->setFovOffset(-7.0f);
        }
        if (ctx.audio) ctx.audio->loop("horror_living", true);
    } else {
        setupLights();
        lights.setDim(1.0f);
        lights.setTint(glm::vec3(1.0f));
        lights.setFlicker(0.0f);

        chandelierTransform = chandelierBase;
        for (Interactable* it : interactables)
            it->reset();

        if (ctx.camera) {
            ctx.camera->setShake(0.0f, 0.0f);
            ctx.camera->setRoll(0.0f);
            ctx.camera->setFovOffset(0.0f);
        }
        if (ctx.audio) ctx.audio->loop("horror_living", false);
    }
}
