#pragma once
// Uses player/Camera.h once it exists, otherwise the engine's stand-in. See core/bridge/README.md.
#if __has_include("player/Camera.h")
#include "player/Camera.h"
#else
#include "core/placeholders/Camera.h"
#endif
