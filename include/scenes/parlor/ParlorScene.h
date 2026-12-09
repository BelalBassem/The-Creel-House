#pragma once
// ParlorScene.h - Mazen. Scene 1: The Parlor (8 textured models, 4 interactions, horror mode).
#include <memory>
#include "app/Model.h"
#include "app/Scene.h"
#include "app/Transform.h"
#include "app/bridge/Camera.h"
#include "scenes/parlor/ParlorInteractables.h"

class ParlorScene : public Scene {
public:
    const char* name() const override { return "The Parlor"; }

    void load() override;
    void update(float dt, GameContext& ctx) override;
    void draw(const Shader& lit) override;
    void setHorror(bool on, GameContext& ctx) override;

private:
    void setupLights();
    void setupInteractables();

    // Room shell (6 separate .obj files; hidden individually in Top/Front/Side views)
    std::unique_ptr<Model> m_floor, m_wallBack, m_wallFront, m_wallLeft, m_wallRight, m_ceiling;

    // 8 distinct parlor furniture models
    std::unique_ptr<Model> m_chairModel, m_clockModel, m_statueModel, m_portraitModel;
    std::unique_ptr<Model> m_chandelierModel, m_tableModel, m_sofaModel, m_cabinetModel;

    // Static furniture transforms
    Transform m_chandelierBase, m_chandelierCurr;
    Transform m_tableTf, m_sofaTf, m_cabinetTf;

    // 4 interactive objects (each uses a different animation type)
    RockingChair     m_chair;
    GrandfatherClock m_clock;
    GothicStatue     m_statue;
    BloodPortrait    m_portrait;

    // State
    CameraMode m_camMode = CameraMode::FirstPerson;
    glm::vec3  m_camPos{0.0f};
    bool       m_horror = false;
    float      m_horrorTime = 0.0f;
};
