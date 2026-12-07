// Haunted House: DMET 502 Project 2. Entry point; everything lives in core/Game.
//   HauntedHouse                     play
//   HauntedHouse --selftest <dir>    scripted tour that saves screenshots to <dir>, then exits
#include <string>
#include "core/Game.h"

int main(int argc, char** argv) {
    Game game;
    if (!game.init()) return 1;
    if (argc >= 3 && std::string(argv[1]) == "--selftest") {
        game.runSelfTest(argv[2]);
        return 0;
    }
    game.run();
    return 0;
}
