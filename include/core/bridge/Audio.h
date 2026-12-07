#pragma once
// Uses audio/Audio.h once it exists, otherwise the engine's stand-in. See core/bridge/README.md.
#if __has_include("audio/Audio.h")
#include "audio/Audio.h"
#else
#include "core/placeholders/Audio.h"
#endif
