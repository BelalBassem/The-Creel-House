#pragma once
// Uses player/Interactable.h once it exists, otherwise the engine's stand-in. See core/bridge/README.md.
#if __has_include("player/Interactable.h")
#include "player/Interactable.h"
#else
#include "core/placeholders/Interactable.h"
#endif
