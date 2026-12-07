#pragma once
// Uses player/InteractionSystem.h once it exists, otherwise the engine's stand-in. See core/bridge/README.md.
#if __has_include("player/InteractionSystem.h")
#include "player/InteractionSystem.h"
#else
#include "core/placeholders/InteractionSystem.h"
#endif
