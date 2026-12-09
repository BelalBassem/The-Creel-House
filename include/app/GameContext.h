#pragma once

class Camera;
class Player;
class Audio;

struct GameContext {
    Camera* camera = nullptr;
    Player* player = nullptr;
    Audio*  audio  = nullptr;
    bool    horror = false;
    float   time   = 0.0f;
};
