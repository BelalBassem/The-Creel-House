#include "scenes/parlor/ParlorScene.h"
#include "app/Shader.h"
#include "app/bridge/Audio.h"

#include <cmath>
#include <string>

namespace {
std::unique_ptr<Model> loadParlorModel(const std::string& relPath) {
    return std::make_unique<Model>(std::string(ASSET_DIR) + "parlor/" + relPath);
}
}

void ParlorScene::load() {
    // Room bounds: 11m wide (X), 3.8m tall (Y), 9m deep (Z)
    roomBox     = {{-5.5f, 0.0f, -4.5f}, {5.5f, 3.8f, 4.5f}};
    walkArea    = {{-4.7f, 0.0f, -3.7f}, {4.7f, 0.0f, 3.7f}};
    spawnPos    = {0.0f, 0.0f, 3.3f};
    spawnYawDeg = 0.0f;

    // 6 separate room-shell models (no file repeated)
    m_floor     = loadParlorModel("room/parlor_floor.obj");
    m_wallBack  = loadParlorModel("room/parlor_wall_back.obj");
    m_wallFront = loadParlorModel("room/parlor_wall_front.obj");
    m_wallLeft  = loadParlorModel("room/parlor_wall_left.obj");
    m_wallRight = loadParlorModel("room/parlor_wall_right.obj");
    m_ceiling   = loadParlorModel("room/parlor_ceiling.obj");

    // 8 distinct textured furniture models
    m_chairModel      = loadParlorModel("rocking_chair/rocking_chair.obj");
    m_clockModel      = loadParlorModel("grandfather_clock/grandfather_clock.obj");
    m_statueModel     = loadParlorModel("gothic_statue/gothic_statue.obj");
    m_portraitModel   = loadParlorModel("portrait/portrait.obj");
    m_chandelierModel = loadParlorModel("chandelier/chandelier.obj");
    m_tableModel      = loadParlorModel("coffee_table/coffee_table.obj");
    m_sofaModel       = loadParlorModel("sofa/sofa.obj");
    m_cabinetModel    = loadParlorModel("cabinet/cabinet.obj");

    // Static furniture placement
    m_sofaTf.position       = {0.0f, 0.0f, -2.5f};
    m_sofaTf.scale          = glm::vec3(1.25f);

    m_tableTf.position      = {0.0f, 0.0f, -0.5f};
    m_tableTf.scale         = glm::vec3(0.95f);

    m_cabinetTf.position    = {3.5f, 0.0f, -3.7f};
    m_cabinetTf.rotationDeg = {0.0f, -20.0f, 0.0f};

    m_chandelierBase.position = {0.0f, 3.8f, -0.5f};
    m_chandelierBase.scale    = glm::vec3(1.35f);
    m_chandelierCurr          = m_chandelierBase;

    setupInteractables();
    setupLights();
}

void ParlorScene::setupInteractables() {
    // 1. Rocking Chair (Rotation) - left of coffee table
    m_chair.name             = "Rocking Chair";
    m_chair.model            = m_chairModel.get();
    m_chair.base.position    = {-2.5f, -0.10f, -0.2f};
    m_chair.base.rotationDeg = {0.0f, 70.0f, 0.0f};
    m_chair.base.scale       = glm::vec3(1.15f);
    m_chair.current          = m_chair.base;
    m_chair.range            = 2.8f;
    m_chair.maxAngleDeg      = 45.0f;
    m_chair.focusCamPos      = {-0.6f, 1.1f, 0.6f};
    m_chair.focusCamTarget   = {-2.5f, 0.55f, -0.2f};

    // 2. Grandfather Clock (Translation) - back-left corner
    m_clock.name             = "Grandfather Clock";
    m_clock.model            = m_clockModel.get();
    m_clock.base.position    = {-3.5f, 0.0f, -3.8f};
    m_clock.base.rotationDeg = {0.0f, 25.0f, 0.0f};
    m_clock.current          = m_clock.base;
    m_clock.range            = 3.0f;
    m_clock.maxAngleDeg      = 40.0f;
    m_clock.focusCamPos      = {-2.6f, 1.25f, -1.5f};
    m_clock.focusCamTarget   = {-3.5f, 1.1f, -3.8f};

    // 3. Gothic Statue (Scaling) - right side of parlor
    m_statue.name             = "Gothic Statue";
    m_statue.model            = m_statueModel.get();
    m_statue.base.position    = {3.1f, 0.02f, 0.1f};
    m_statue.base.rotationDeg = {0.0f, -110.0f, 0.0f};
    m_statue.base.scale       = glm::vec3(0.85f);
    m_statue.current          = m_statue.base;
    m_statue.range            = 3.2f;
    m_statue.maxAngleDeg      = 42.0f;
    m_statue.focusCamPos      = {0.9f, 1.1f, 0.6f};
    m_statue.focusCamTarget   = {3.1f, 0.85f, 0.1f};

    // 4. Fancy Portrait (Color + Emissive) - hanging on back wall
    m_portrait.name           = "Portrait Painting";
    m_portrait.model          = m_portraitModel.get();
    m_portrait.base.position  = {0.0f, 2.15f, -4.46f};
    m_portrait.base.scale     = glm::vec3(2.2f);
    m_portrait.current        = m_portrait.base;
    m_portrait.range          = 3.5f;
    m_portrait.maxAngleDeg    = 38.0f;
    m_portrait.focusCamPos    = {0.0f, 2.15f, -2.5f};
    m_portrait.focusCamTarget = {0.0f, 2.15f, -4.46f};

    interactables = {&m_chair, &m_clock, &m_statue, &m_portrait};
}

void ParlorScene::setupLights() {
    lights.ambient = 0.09f;

    // 1. Directional: cool moonlight
    lights.dir.direction = {-0.35f, -0.85f, -0.40f};
    lights.dir.color     = {0.55f, 0.68f, 0.95f};
    lights.dir.intensity = 0.45f;

    // 2. Point lights: chandelier + back wall warm lamp + side accent
    lights.points.clear();
    lights.points.push_back({{0.0f, 2.75f, -0.5f}, {1.00f, 0.82f, 0.55f}, 1.4f, 10.5f});
    lights.points.push_back({{-2.2f, 2.00f, -3.2f}, {1.00f, 0.58f, 0.25f}, 1.0f,  7.5f});
    lights.points.push_back({{3.0f, 1.70f, -1.0f}, {1.00f, 0.70f, 0.40f}, 0.9f,  7.0f});

    // 3. Spotlight (flashlight): position/direction updated every frame by Game.cpp
    lights.spot.color     = {1.0f, 0.97f, 0.90f};
    lights.spot.intensity = 2.2f;
    lights.spot.innerDeg  = 15.0f;
    lights.spot.outerDeg  = 24.0f;
}

void ParlorScene::update(float dt, GameContext& ctx) {
    m_camMode = ctx.camera ? ctx.camera->mode() : CameraMode::FirstPerson;
    m_camPos  = ctx.camera ? ctx.camera->position() : glm::vec3(0.0f);

    // Boost moonlight slightly in Top/Front/Side views where the flashlight is far away
    bool overview = (m_camMode == CameraMode::Top ||
                     m_camMode == CameraMode::Front ||
                     m_camMode == CameraMode::Side);
    lights.dir.intensity = overview ? 1.05f : 0.45f;

    if (!m_horror) return;

    m_horrorTime += dt;

    // 1. Autonomous object animations
    for (Interactable* it : interactables) it->horrorIdle(dt);

    // Chandelier + its point light swing together like a pendulum
    float sway = std::sin(m_horrorTime * 2.2f);
    m_chandelierCurr.rotationDeg.z = 16.0f * sway;
    lights.points[0].position = {0.55f * sway, 2.75f, -0.5f};

    // 2. Camera movement (heartbeat shake + subtle roll)
    if (ctx.camera) {
        float beat = 0.03f + 0.04f * std::pow(0.5f + 0.5f * std::sin(m_horrorTime * 5.0f), 4.0f);
        ctx.camera->setShake(beat, 15.0f);
        ctx.camera->setRoll(4.5f * std::sin(m_horrorTime * 1.4f));
    }
}

void ParlorScene::draw(const Shader& lit) {
    const glm::mat4 id(1.0f);

    // Room shell: skip any wall/ceiling the camera is outside of (handles Top/Front/Side & Third-Person)
    m_floor->draw(lit, id);
    if (m_camPos.z > roomBox.min.z) m_wallBack->draw(lit, id);
    if (m_camPos.z < roomBox.max.z) m_wallFront->draw(lit, id);
    if (m_camPos.x > roomBox.min.x) m_wallLeft->draw(lit, id);
    if (m_camPos.x < roomBox.max.x) m_wallRight->draw(lit, id);
    if (m_camPos.y < roomBox.max.y) m_ceiling->draw(lit, id);

    // Static furniture (hide chandelier in Top view so it doesn't cover the center table)
    m_sofaModel->draw(lit, m_sofaTf.matrix());
    m_tableModel->draw(lit, m_tableTf.matrix());
    m_cabinetModel->draw(lit, m_cabinetTf.matrix());
    if (m_camMode != CameraMode::Top)
        m_chandelierModel->draw(lit, m_chandelierCurr.matrix());

    // 4 interactive objects
    for (const Interactable* it : interactables) it->draw(lit);
}

void ParlorScene::setHorror(bool on, GameContext& ctx) {
    m_horror = on;
    m_horrorTime = 0.0f;

    if (on) {
        // Light horror: dim, eerie tint, erratic flicker, ghostly green + crimson lamps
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
        if (ctx.audio) ctx.audio->loop("horror_parlor", true);
    } else {
        // Cleanly restore lights, camera, chandelier, interactables, and audio
        setupLights();
        lights.setDim(1.0f);
        lights.setTint(glm::vec3(1.0f));
        lights.setFlicker(0.0f);

        m_chandelierCurr = m_chandelierBase;
        for (Interactable* it : interactables) it->reset();

        if (ctx.camera) {
            ctx.camera->setShake(0.0f, 0.0f);
            ctx.camera->setRoll(0.0f);
            ctx.camera->setFovOffset(0.0f);
        }
        if (ctx.audio) ctx.audio->loop("horror_parlor", false);
    }
}
