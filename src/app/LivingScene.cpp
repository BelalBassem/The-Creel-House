#include "app/LivingScene.h"
#include "shader.h"
#include "app/Audio.h"

#include <cmath>

void LivingScene::load() {
    roomBox = {{-5.5, 0.0, -4.5}, {5.5, 3.8, 4.5}};
    walkArea = {{-4.7, 0.0, -3.7}, {4.7, 0.0, 3.7}};
    spawnPosition = {0.0, 0.0, 3.3};
    spawnAngle = 0.0;

    floor.load("assets/living/room/living_floor.obj");
    wallBack.load("assets/living/room/living_wall_back.obj");
    wallFront.load("assets/living/room/living_wall_front.obj");
    wallLeft.load("assets/living/room/living_wall_left.obj");
    wallRight.load("assets/living/room/living_wall_right.obj");
    ceiling.load("assets/living/room/living_ceiling.obj");

    chairModel.load("assets/living/rocking_chair/rocking_chair.obj");
    clockModel.load("assets/living/grandfather_clock/grandfather_clock.obj");
    statueModel.load("assets/living/gothic_statue/gothic_statue.obj");
    portraitModel.load("assets/living/portrait/portrait.obj");
    chandelierModel.load("assets/living/chandelier/chandelier.obj");
    tableModel.load("assets/living/coffee_table/coffee_table.obj");
    sofaModel.load("assets/living/sofa/sofa.obj");
    cabinetModel.load("assets/living/cabinet/cabinet.obj");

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
    chair.model = &chairModel;
    chair.base.position = {-2.5, -0.10, -0.2};
    chair.base.rotationDeg = {0.0, 70.0, 0.0};
    chair.base.scale = glm::vec3(1.15);
    chair.current = chair.base;
    chair.range = 2.8;
    chair.maxAngleDegree = 45.0;
    chair.cameraPosition = {-0.6, 1.1, 0.6};
    chair.cameraNormal = {-2.5, 0.55, -0.2};

    clock.name = "Grandfather Clock";
    clock.model = &clockModel;
    clock.base.position = {-3.5, 0.0, -3.8};
    clock.base.rotationDeg = {0.0, 25.0, 0.0};
    clock.current = clock.base;
    clock.range = 3.0;
    clock.maxAngleDegree = 40.0;
    clock.cameraPosition = {-2.6, 1.25, -1.5};
    clock.cameraNormal = {-3.5, 1.1, -3.8};

    statue.name = "Gothic Statue";
    statue.model = &statueModel;
    statue.base.position = {3.1, 0.02, 0.1};
    statue.base.rotationDeg = {0.0, -110.0, 0.0};
    statue.base.scale = glm::vec3(0.85);
    statue.current = statue.base;
    statue.range = 3.2;
    statue.maxAngleDegree = 42.0;
    statue.cameraPosition = {0.9, 1.1, 0.6};
    statue.cameraNormal = {3.1, 0.85, 0.1};

    portrait.name = "Portrait Painting";
    portrait.model = &portraitModel;
    portrait.base.position = {0.0, 2.15, -4.46};
    portrait.base.scale = glm::vec3(2.2);
    portrait.current = portrait.base;
    portrait.range = 3.5;
    portrait.maxAngleDegree = 38.0;
    portrait.cameraPosition = {0.0, 2.15, -2.5};
    portrait.cameraNormal = {0.0, 2.15, -4.46};

    interactables = {&chair, &clock, &statue, &portrait};
}

void LivingScene::setupLights() {
    lights.ambient = 0.09;

    lights.dir.direction = {-0.35, -0.85, -0.40};
    lights.dir.color = {1.0, 0.94, 0.80};
    lights.dir.intensity = 0.45;

    lights.points.clear();
    lights.points.push_back({{0.0, 2.75, -0.5}, {1.00, 0.82, 0.55}, 1.4, 10.5});

    lights.spot.color = {1.0, 0.97, 0.90};
    lights.spot.intensity = 2.2;
    lights.spot.innerDeg = 15.0;
    lights.spot.outerDeg = 24.0;
}

void LivingScene::update(float dt, GameContext& context) {
    if (context.camera) {
        camMode = context.camera->mode();
        camPos = context.camera->position();
    }

    if (context.camera) {
        lights.spot.position = context.camera->position();
        lights.spot.direction = context.camera->front();
    }

    if (!horror)
        return;

    horrorTime += dt;

    for (Interactable* it : interactables)
        it->horrorIdle(dt);

    float sway = sin(horrorTime * 2.2);
    chandelierTransform.rotationDeg.z = 16.0 * sway;
    lights.points[0].position = {0.55 * sway, 2.75, -0.5};

    if (context.camera) {
        float beat = 0.04 + 0.03 * sin(horrorTime * 5.0);
        context.camera->setShake(beat, 15.0);
        context.camera->setRoll(4.5 * sin(horrorTime * 1.4));
    }
}

void LivingScene::draw(const Shader& lit) {
    glm::mat4 identity(1.0);

    floor.Draw(lit, identity);
    if (camPos.z > roomBox.min.z)
        wallBack.Draw(lit, identity);
    if (camPos.z < roomBox.max.z)
        wallFront.Draw(lit, identity);
    if (camPos.x > roomBox.min.x)
        wallLeft.Draw(lit, identity);
    if (camPos.x < roomBox.max.x)
        wallRight.Draw(lit, identity);
    if (camPos.y < roomBox.max.y)
        ceiling.Draw(lit, identity);

    sofaModel.Draw(lit, sofaTransform.matrix());
    tableModel.Draw(lit, tableTransform.matrix());
    cabinetModel.Draw(lit, cabinetTransform.matrix());
    if (camMode != CameraMode::Top)
        chandelierModel.Draw(lit, chandelierTransform.matrix());

    for (const Interactable* it : interactables)
        it->draw(lit);
}

void LivingScene::setHorror(bool on, GameContext& context) {
    horror = on;
    horrorTime = 0.0;

    if (on) {
        lights.setDim(0.55);
        lights.setTint({0.82, 1.0, 0.82});
        lights.setFlicker(6.5);
        lights.points[0].color = {0.18, 1.0, 0.30};

        if (context.camera) {
            context.camera->setShake(0.05, 15.0);
            context.camera->setRoll(4.0);
            context.camera->setFovOffset(-7.0);
        }
        context.audio->loop("horror_living", true);
        context.audio->loop("living_background" , false);

    } else {
        setupLights();
        lights.setDim(1.0);
        lights.setTint(glm::vec3(1.0));
        lights.setFlicker(0.0);

        chandelierTransform = chandelierBase;
        for (Interactable* it : interactables)
            it->reset();

        if (context.camera) {
            context.camera->setShake(0.0, 0.0);
            context.camera->setRoll(0.0);
            context.camera->setFovOffset(0.0);
        }
        context.audio->loop("horror_living", false);
        context.audio->loop("living_background" , true);
    }
}

void LivingScene::clear() {
    interactables.clear();
    floor.clear();
    wallBack.clear();
    wallFront.clear();
    wallLeft.clear();
    wallRight.clear();
    ceiling.clear();
    chairModel.clear();
    clockModel.clear();
    statueModel.clear();
    portraitModel.clear();
    chandelierModel.clear();
    tableModel.clear();
    sofaModel.clear();
    cabinetModel.clear();
}
