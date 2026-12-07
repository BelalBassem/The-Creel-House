#pragma once
// Uses lighting/Lights.h once it exists, otherwise the engine's stand-in. See core/bridge/README.md.
#if __has_include("lighting/Lights.h")
#include "lighting/Lights.h"
#else
#include "core/placeholders/Lights.h"
#endif
