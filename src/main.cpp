#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#undef MINIAUDIO_IMPLEMENTATION

#include "app/Game.h"

int main() {
    Game game;
    if (!game.init())
        return 1;
    game.run();
    return 0;
}
