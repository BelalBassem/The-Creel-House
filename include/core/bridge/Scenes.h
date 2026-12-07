#pragma once
// Creates the two rooms. Uses ParlorScene / NurseryScene once their headers exist,
// otherwise a placeholder TestScene. See core/bridge/README.md.
#include <memory>
#include "core/Scene.h"

#if __has_include("scenes/parlor/ParlorScene.h")
#include "scenes/parlor/ParlorScene.h"
#define HH_HAVE_PARLOR 1
#else
#define HH_HAVE_PARLOR 0
#endif

#if __has_include("scenes/nursery/NurseryScene.h")
#include "scenes/nursery/NurseryScene.h"
#define HH_HAVE_NURSERY 1
#else
#define HH_HAVE_NURSERY 0
#endif

#if !HH_HAVE_PARLOR || !HH_HAVE_NURSERY
#include "core/placeholders/TestScene.h"
#endif

inline std::unique_ptr<Scene> makeParlorScene() {
#if HH_HAVE_PARLOR
    return std::make_unique<ParlorScene>();
#else
    return std::make_unique<TestScene>("The Parlor (placeholder)", 0);
#endif
}

inline std::unique_ptr<Scene> makeNurseryScene() {
#if HH_HAVE_NURSERY
    return std::make_unique<NurseryScene>();
#else
    return std::make_unique<TestScene>("The Nursery (placeholder)", 1);
#endif
}
