#include "app/AtticScene.h"

void AtticScene::load() {
    room = std::make_unique<Model>("assets/attic/silent_hill_attic/silent_hill_attic_clean.obj");
    fan = std::make_unique<Model>("assets/attic/floor_fan/floor_fan.obj");
    bookShelf = std::make_unique<Model>("assets/attic/old_bookshelf/old_bookshelf.obj");
    tv = std::make_unique<Model>("assets/attic/soviet_crt_tv/soviet_crt_tv.obj");
    portal = std::make_unique<Model>("assets/attic/upside_down_portal/upside_down_portal.obj");
    vecnaStatue = std::make_unique<Model>("assets/attic/vecna_sculpt/vecna_sculpt.obj");
    vecnaBody = std::make_unique<Model>("assets/attic/vecna_with_tendrils/vecna_with_tendrils.obj");
    radio = std::make_unique<Model>("assets/attic/vintage_radio/vintage_radio.obj");
    walkie = std::make_unique<Model>("assets/attic/walkie_talkie/walkie_talkie.obj");

    roomTransform.scale = glm::vec3(0.01f);
    roomTransform.position = {3.0f, -3.28f, 0.0f};
    fanTransform.position = {-2.18f, 0.02f, -1.32f};

    bookShelfTransform.position = {3.195f, 0.62f, 1.90f};
    bookShelfTransform.scale = glm::vec3(0.61f);
    bookShelfTransform.rotationDeg.y = -90.0f;

    tvTransform.position = {0.02f, 0.687f, -2.58f};
    tvTransform.scale = glm::vec3(0.075f);

    portalTransform.position = {0.84f, 0.91f, 3.03f};
    portalTransform.scale = {0.76f, 0.82f, 0.50f};
    portalTransform.rotationDeg.y = 180.0f;

    vecnaStatueTransform.position = {3.173f, 1.23f, 1.90f};
    vecnaStatueTransform.scale = glm::vec3(4.09f);
    vecnaStatueTransform.rotationDeg.y = -90.0f;

    vecnaBodyTransform.position = {2.47f, 0.32f, 0.32f};
    vecnaBodyTransform.scale = glm::vec3(0.90f);
    vecnaBodyTransform.rotationDeg.y = -90.0f;

    radioTransform.position = {3.195f, 1.008f, 1.766f};
    radioTransform.scale = glm::vec3(0.112f);
    radioTransform.rotationDeg.y = -90.0f;

    walkieTransform.position = {3.158f, 1.031f, 2.041f};
    walkieTransform.scale = glm::vec3(0.193f);
    walkieTransform.rotationDeg.y = -90.0f;

    portalInteraction.name = "Portal";
    portalInteraction.model = portal.get();
    portalInteraction.base = portalTransform;
    portalInteraction.current = portalInteraction.base;
    portalInteraction.range = 2.5f;
    portalInteraction.maxAngleDeg = 45.0f;

    vecnaInteraction.name = "Vecna";
    vecnaInteraction.model = vecnaBody.get();
    vecnaInteraction.base = vecnaBodyTransform;
    vecnaInteraction.current = vecnaInteraction.base;
    vecnaInteraction.range = 2.5f;
    vecnaInteraction.maxAngleDeg = 45.0f;

    interactables = {&portalInteraction, &vecnaInteraction};

    spawnPos = {0.0f, 0.0f, 0.25f};
    walkArea = {{-1.8f, 0.0f, -1.8f}, {1.8f, 0.0f, 2.0f}};
    roomBox = {room->minBounds * roomTransform.scale + roomTransform.position,
               room->maxBounds * roomTransform.scale + roomTransform.position};
    lights.ambient = 0.65f;
    lights.points = {{{-0.3f, 2.0f, -0.6f}, {1.0f, 0.92f, 0.8f}, 0.8f, 6.0f}};
}

void AtticScene::draw(const Shader& lit) {
    room->Draw(lit, roomTransform.matrix());
    fan->Draw(lit, fanTransform.matrix());
    bookShelf->Draw(lit, bookShelfTransform.matrix());
    tv->Draw(lit, tvTransform.matrix());
    portalInteraction.draw(lit);
    vecnaStatue->Draw(lit, vecnaStatueTransform.matrix());
    vecnaInteraction.draw(lit);
    radio->Draw(lit, radioTransform.matrix());
    walkie->Draw(lit, walkieTransform.matrix());
}

void AtticScene::update(float, GameContext&) {}

void AtticScene::setHorror(bool, GameContext&) {}
