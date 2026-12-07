#pragma once
// Uses player/Player.h once it exists, otherwise the engine's stand-in. See core/bridge/README.md.
#if __has_include("player/Player.h")
#include "player/Player.h"
#else
#include "core/placeholders/Player.h"
#endif
