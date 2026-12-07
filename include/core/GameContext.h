#pragma once

class Camera;
class Player;
class Audio;

// Handed to scenes every frame (update / setHorror / onEnter / onExit).
struct GameContext {
    Camera* camera = nullptr;
    Player* player = nullptr;
    Audio*  audio  = nullptr;
    bool    horror = false;   // horror mode on in the current scene
    float   time   = 0.0f;    // seconds since start
};
