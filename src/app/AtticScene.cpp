#include "app/AtticScene.h"
#include "camera.h"
#include "app/Audio.h"
#include <cmath>

void AtticScene::load() {
    room.load("assets/attic/silent_hill_attic/silent_hill_attic_clean.obj");
    roomTop.load("assets/attic/silent_hill_attic/silent_hill_attic_top.obj");
    roomFront.load("assets/attic/silent_hill_attic/silent_hill_attic_front.obj");
    roomSide.load("assets/attic/silent_hill_attic/silent_hill_attic_side.obj");
    fanStand.load("assets/attic/floor_fan/floor_fan.obj");
    fanHead.load("assets/attic/floor_fan/floor_fan_head.obj");
    bookShelf.load("assets/attic/old_bookshelf/old_bookshelf.obj");
    tv.load("assets/attic/soviet_crt_tv/soviet_crt_tv.obj");
    portal.load("assets/attic/upside_down_portal/upside_down_portal.obj");
    vecnaStatue.load("assets/attic/vecna_sculpt/vecna_sculpt.obj");
    vecnaBody.load("assets/attic/vecna_with_tendrils/vecna_with_tendrils.obj");
    radio.load("assets/attic/vintage_radio/vintage_radio.obj");
    walkie.load("assets/attic/walkie_talkie/walkie_talkie.obj");

    fireplace.load("assets/attic/fireplace/fireplace.obj");
    fireplaceTransform.position = {1.0, 0.0, -1.8};
    fireplaceTransform.scale = glm::vec3(2.0);

    roomTransform.scale = glm::vec3(0.01);
    roomTransform.position = {3.0, -3.28, 0.0};
    fanStandTransform.position = {-2.18, 0.02, -1.32};

    bookShelfTransform.position = {3.195, 0.62, 1.90};
    bookShelfTransform.scale = glm::vec3(0.61);
    bookShelfTransform.rotationDeg.y = -90.0;

    tvTransform.position = {0.02, 0.687, -2.58};
    tvTransform.scale = glm::vec3(0.075);

    portalTransform.position = {0.84, 0.91, 3.03};
    portalTransform.scale = {0.76, 0.82, 0.50};
    portalTransform.rotationDeg.y = 180.0;

    vecnaStatueTransform.position = {3.173, 1.23, 1.90};
    vecnaStatueTransform.scale = glm::vec3(4.09);
    vecnaStatueTransform.rotationDeg.y = -90.0;

    vecnaBodyTransform.position = {2.47, 0.32, 0.32};
    vecnaBodyTransform.scale = glm::vec3(0.90);
    vecnaBodyTransform.rotationDeg.y = -90.0;

    radioTransform.position = {3.195, 1.008, 1.766};
    radioTransform.scale = glm::vec3(0.112);
    radioTransform.rotationDeg.y = -90.0;

    portalInteraction.name = "Portal";
    portalInteraction.model = &portal;
    portalInteraction.base = portalTransform;
    portalInteraction.current = portalInteraction.base;
    portalInteraction.range = 2.5;
    portalInteraction.maxAngleDegree = 45.0;

    vecnaInteraction.name = "Vecna";
    vecnaInteraction.model = &vecnaBody;
    vecnaInteraction.base = vecnaBodyTransform;
    vecnaInteraction.current = vecnaInteraction.base;
    vecnaInteraction.range = 2.5;
    vecnaInteraction.maxAngleDegree = 45.0;

    fanHeadInteraction.name = "Floor Fan";
    fanHeadInteraction.model = &fanHead;
    fanHeadInteraction.base = fanStandTransform;
    const glm::vec4 fanHeadPivot{0.0, 0.974884, 0.0, 1.0};
    fanHeadInteraction.base.position = glm::vec3(fanStandTransform.matrix() * fanHeadPivot);
    fanHeadInteraction.reset();
    fanHeadInteraction.range = 2.3;
    fanHeadInteraction.maxAngleDegree = 35.0;
    fanHeadInteraction.cameraNormal = fanHeadInteraction.center();
    fanHeadInteraction.cameraPosition = fanHeadInteraction.cameraNormal + glm::vec3(0.48, 0.11, 0.65);

    walkieInteraction.name = "Walkie-Talkie";
    walkieInteraction.model = &walkie;
    walkieInteraction.base.position = {3.158, 1.031, 2.041};
    walkieInteraction.base.scale = glm::vec3(0.193);
    walkieInteraction.base.rotationDeg.y = -90.0;
    walkieInteraction.reset();
    walkieInteraction.range = 2.2;
    walkieInteraction.maxAngleDegree = 25.0;
    walkieInteraction.cameraNormal = walkieInteraction.center();
    walkieInteraction.cameraPosition = walkieInteraction.cameraNormal + glm::vec3(-0.25, 0.06, 0.04);

    interactables = {&portalInteraction, &vecnaInteraction, &fanHeadInteraction, &walkieInteraction};

    spawnPosition = {0.0, 0.0, 0.25};
    walkArea = {{-1.8, 0.0, -1.8}, {1.8, 0.0, 2.0}};
    roomBox = {room.minBounds * roomTransform.scale + roomTransform.position,room.maxBounds * roomTransform.scale + roomTransform.position};
    lights.ambient = 0.12;
    lights.dir.direction = {-0.3, -1.0, -0.2};
    lights.dir.color = {0.45, 0.60, 1.0};
    lights.dir.intensity = 0.45;
    lights.points = {{{1.0, 0.45, -1.55}, {1.0, 0.35, 0.08}, 1.8, 6.0, 1.0, 0.55}};
    lights.spot.position = {-1.5, 2.3, 1.8};
    lights.spot.direction = glm::normalize(vecnaInteraction.center() - lights.spot.position);
    lights.spot.color = {0.80, 0.85, 1.0};
    lights.spot.intensity = 2.8;
    lights.spot.innerDeg = 18.0;
    lights.spot.outerDeg = 28.0;
}

void AtticScene::draw(const Shader& lit, CameraMode mode) {
    if (mode == CameraMode::Top)
    roomTop.Draw(lit, roomTransform.matrix());
    else if (mode == CameraMode::Front)
        roomFront.Draw(lit, roomTransform.matrix());
    else if (mode == CameraMode::Side)
        roomSide.Draw(lit, roomTransform.matrix());
    else
        room.Draw(lit, roomTransform.matrix());
    fireplace.Draw(lit, fireplaceTransform.matrix());
    fanStand.Draw(lit, fanStandTransform.matrix());
    fanHeadInteraction.draw(lit);
    bookShelf.Draw(lit, bookShelfTransform.matrix());
    tv.Draw(lit, tvTransform.matrix());

    glm::vec3 portalGlow = portalInteraction.glow;
    if (horror) {
        const float amount = 0.5 + 0.5 * std::sin(22.0 * horrorTime);
        portalGlow += glm::vec3(0.65, 0.08, 0.02) * amount;
    }
    portal.Draw(lit, portalInteraction.current.matrix(), portalInteraction.scale, portalGlow);

    vecnaStatue.Draw(lit, vecnaStatueTransform.matrix());
    vecnaInteraction.draw(lit);
    radio.Draw(lit, radioTransform.matrix());
    walkieInteraction.draw(lit);
}

void AtticScene::update(float t, GameContext&) {
    if (horror) {
        horrorTime += t;
        flick += t;
        if (flick >= 0.5) {
            flick -= 0.5;
        }
        if (flick >= 0.4) {
            lights.setDim(0.0);
        } else {
            lights.setDim(0.55);
        }

        const float amount = 0.5 * (1.0 - std::cos(9.0 * horrorTime));
        const float difference = vecnaInteraction.current.position.y - vecnaInteraction.base.position.y;
        vecnaInteraction.base.position.y = vecnaBodyTransform.position.y + amount;
        vecnaInteraction.current.position.y = vecnaInteraction.base.position.y + difference;
    }
}

void AtticScene::setHorror(bool value, GameContext& context) {
    horror = value;
    horrorTime = 0.0;
    flick = 0.0;

    if (horror) {
        lights.setDim(0.55);
        context.camera->setShake(0.025, 5.0);
        context.audio->loop("horror_attic", true);
        context.audio->loop("attic_background", false);
    } else {
        lights.setDim(1.0);
        context.camera->setShake(0.0, 0.0);
        const float difference = vecnaInteraction.current.position.y - vecnaInteraction.base.position.y;
        vecnaInteraction.base.position.y = vecnaBodyTransform.position.y;
        vecnaInteraction.current.position.y = vecnaInteraction.base.position.y + difference;
        context.audio->loop("horror_attic", false);
        context.audio->loop("attic_background", true);    
    }
}

void AtticScene::clear() {
    interactables.clear();
    room.clear();
    roomTop.clear();
    roomFront.clear();
    roomSide.clear();
    fanStand.clear();
    fanHead.clear();
    bookShelf.clear();
    tv.clear();
    portal.clear();
    vecnaStatue.clear();
    vecnaBody.clear();
    radio.clear();
    walkie.clear();
    fireplace.clear();
}
