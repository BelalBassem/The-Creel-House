#include "app/AtticScene.h"
#include "camera.h"
#include "app/Audio.h"
#include <cmath>

void AtticScene::load() {
    room = std::make_unique<Model>("assets/attic/silent_hill_attic/silent_hill_attic_clean.obj");
    fanStand = std::make_unique<Model>("assets/attic/floor_fan/floor_fan.obj");
    fanHead = std::make_unique<Model>("assets/attic/floor_fan/floor_fan_head.obj");
    bookShelf = std::make_unique<Model>("assets/attic/old_bookshelf/old_bookshelf.obj");
    tv = std::make_unique<Model>("assets/attic/soviet_crt_tv/soviet_crt_tv.obj");
    portal = std::make_unique<Model>("assets/attic/upside_down_portal/upside_down_portal.obj");
    vecnaStatue = std::make_unique<Model>("assets/attic/vecna_sculpt/vecna_sculpt.obj");
    vecnaBody = std::make_unique<Model>("assets/attic/vecna_with_tendrils/vecna_with_tendrils.obj");
    radio = std::make_unique<Model>("assets/attic/vintage_radio/vintage_radio.obj");
    walkie = std::make_unique<Model>("assets/attic/walkie_talkie/walkie_talkie.obj");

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
    portalInteraction.model = portal.get();
    portalInteraction.base = portalTransform;
    portalInteraction.current = portalInteraction.base;
    portalInteraction.range = 2.5;
    portalInteraction.maxAngleDeg = 45.0;

    vecnaInteraction.name = "Vecna";
    vecnaInteraction.model = vecnaBody.get();
    vecnaInteraction.base = vecnaBodyTransform;
    vecnaInteraction.current = vecnaInteraction.base;
    vecnaInteraction.range = 2.5;
    vecnaInteraction.maxAngleDeg = 45.0;

    fanHeadInteraction.name = "Floor Fan";
    fanHeadInteraction.model = fanHead.get();
    fanHeadInteraction.base = fanStandTransform;
    const glm::vec4 fanHeadPivot{0.0, 0.974884, 0.0, 1.0};
    fanHeadInteraction.base.position = glm::vec3(fanStandTransform.matrix() * fanHeadPivot);
    fanHeadInteraction.reset();
    fanHeadInteraction.range = 2.3;
    fanHeadInteraction.maxAngleDeg = 35.0;
    fanHeadInteraction.focusCamTarget = fanHeadInteraction.center();
    fanHeadInteraction.focusCamPos = fanHeadInteraction.focusCamTarget + glm::vec3(0.48, 0.11, 0.65);

    walkieInteraction.name = "Walkie-Talkie";
    walkieInteraction.model = walkie.get();
    walkieInteraction.base.position = {3.158, 1.031, 2.041};
    walkieInteraction.base.scale = glm::vec3(0.193);
    walkieInteraction.base.rotationDeg.y = -90.0;
    walkieInteraction.reset();
    walkieInteraction.range = 2.2;
    walkieInteraction.maxAngleDeg = 25.0;
    walkieInteraction.focusCamTarget = walkieInteraction.center();
    walkieInteraction.focusCamPos = walkieInteraction.focusCamTarget + glm::vec3(-0.25, 0.06, 0.04);

    interactables = {&portalInteraction, &vecnaInteraction, &fanHeadInteraction, &walkieInteraction};

    spawnPos = {0.0, 0.0, 0.25};
    walkArea = {{-1.8, 0.0, -1.8}, {1.8, 0.0, 2.0}};
    roomBox = {room->minBounds * roomTransform.scale + roomTransform.position,
               room->maxBounds * roomTransform.scale + roomTransform.position};
    lights.ambient = 0.65;
    lights.points = {{{-0.3, 2.0, -0.6}, {1.0, 0.92, 0.8}, 0.8, 6.0}};
}

void AtticScene::draw(const Shader& lit) {
    room->Draw(lit, roomTransform.matrix());
    fanStand->Draw(lit, fanStandTransform.matrix());
    fanHeadInteraction.draw(lit);
    bookShelf->Draw(lit, bookShelfTransform.matrix());
    tv->Draw(lit, tvTransform.matrix());

    glm::vec3 portalGlow = portalInteraction.emissive;
    if (horror) {
        const float amount = 0.5 + 0.5 * std::sin(22.0 * horrorTime);
        portalGlow += glm::vec3(0.65, 0.08, 0.02) * amount;
    }
    portal->Draw(lit, portalInteraction.current.matrix(), portalInteraction.tint, portalGlow);

    vecnaStatue->Draw(lit, vecnaStatueTransform.matrix());
    vecnaInteraction.draw(lit);
    radio->Draw(lit, radioTransform.matrix());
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
