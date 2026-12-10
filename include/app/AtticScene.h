#pragma once
#include "app/Scene.h"
#include <memory>
#include "model.h"
#include "../include/app/AtticInteraction.h"
#include "app/Transform.h"
class AtticScene : public Scene {
public:
    const char* name() const override { return "The Attic"; }
    void load() override;
    void update(float dt, GameContext& ctx) override;
    void draw(const Shader& lit) override;
    void setHorror(bool on, GameContext& ctx) override;

private:
    std::unique_ptr<Model> room, fan, bookShelf, tv, portal;
    std::unique_ptr<Model> vecnaStatue, vecnaBody, radio, walkie;

    PortalInteraction portalInteraction;
    VecnaInteraction vecnaInteraction;
    FanHeadInteraction fanHeadInteraction;
    TVScreenInteraction tvScreenInteraction;
    
    Transform roomTransform, fanTransform, bookShelfTransform, tvTransform, portalTransform;
    Transform vecnaStatueTransform, vecnaBodyTransform, radioTransform, walkieTransform;
};
