#pragma once
#include <vector>
#include "app/AABB.h"
#include "app/GameContext.h"
#include "app/Lights.h"
#include "model.h"
#include "app/AtticInteraction.h"
#include "app/Transform.h"
#include "camera.h"
class AtticScene {
public:
    const char* name() const {
        return "The Attic"; 
    }
    void load();
    void clear();
    void update(float dt, GameContext& context);
    void draw(const Shader& lit, CameraMode mode);
    void setHorror(bool on, GameContext& context);

    AABB walkArea;
    AABB roomBox;
    glm::vec3 spawnPosition = {0.0, 0.0, 0.0};
    float spawnAngle = 0;
    LightSetup lights;
    std::vector<Interactable*> interactables;

private:
    Model room, roomTop, roomFront, roomSide, fanStand, fanHead, bookShelf, tv, portal;
    Model vecnaStatue, vecnaBody, radio, walkie, fireplace;

    PortalInteraction portalInteraction;
    VecnaInteraction vecnaInteraction;
    FanHeadInteraction fanHeadInteraction;
    WalkieTalkieInteraction walkieInteraction;
    
    Transform roomTransform, fanStandTransform, bookShelfTransform, tvTransform, portalTransform;
    Transform vecnaStatueTransform, vecnaBodyTransform, radioTransform, fireplaceTransform;

    bool horror = false;
    double horrorTime = 0.0;
    double flick = 0.0;
};
