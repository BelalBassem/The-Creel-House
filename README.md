# Haunted House: DMET 502 Project 2 (3D World Navigation)

**German University in Cairo · DMET 502 Computer Graphics · Winter 2026**
**Team:** Karam · Azar · Mazen · Belal
**Deadline:** Saturday, December 12, 2026 @ 11:59 PM. **Plan to submit on Saturday afternoon, not at 11:58 PM.**

---

## 1. The game

You play a paranormal investigator exploring an abandoned house at night with a flashlight. The house has two rooms, and you can switch between them at any time. You walk around, inspect the objects inside, and see what reacts. Press **H** and the house shows its true face: each room has its own horror effect.

| | Scene 1: **The Parlor** | Scene 2: **The Nursery** |
|---|---|---|
| Owner | **Mazen** | **Belal** |
| Idea | An old living room with a fireplace, piano, portraits and a grandfather clock | A child's bedroom with a crib, toys, a wardrobe and a music box |
| Horror effect (H) | Mazen designs it | Belal designs it |

> **Mazen and Belal own their scenes completely.** They can change anything about their scene: models, layout, interactions, horror effect, even the whole theme. Their only obligations are the scene rules in §6 and the shared interfaces in §5.

**Aim of the game (for the video voiceover):** explore both rooms, find and trigger all 8 interactive objects (4 per room), and survive the horror mode.

---

## 2. Team and responsibilities (summary)

| Member | Role | Owns |
|---|---|---|
| **Karam** | Engine, rendering and integration lead | Window and game loop, `Shader`, `Model` (OBJ + textures), `Transform`, `Scene` base class, `SceneManager`, key dispatch, HUD buttons, builds and merges, final zip submission |
| **Azar** | Player, camera and interaction system | Player model, movement and boundaries, first- and third-person cameras, Top/Front/Side views, `Interactable` base class, `InteractionSystem` (range, angle, camera fly-to, reset), camera horror tools (shake, roll, FOV) |
| **Mazen** | Scene 1 (Parlor) and lighting | `ParlorScene` (8+ models, 4 interactions, its horror effect), the lighting system shared by both scenes (`LightSetup`, `lit` shader, flicker, L key, horror light tools) |
| **Belal** | Scene 2 (Nursery), audio and video | `NurseryScene` (8+ models, 4 interactions, its horror effect), `Audio` (miniaudio, 5+ sounds), video recording and editing |

Detailed task lists are in §7.

---

## 3. Controls

| Key | Action | Implemented by |
|---|---|---|
| **W / S** | Move forward / backward (time-based) | Azar |
| **A / D** | Move left / right | Azar |
| **Arrow keys** | Turn the view left, right, up, down | Azar |
| **E** | Interact with the nearest object (only works within that object's range and viewing angle) | Azar |
| **1 / 2** | Switch to the Parlor / Nursery (works at any time) | Karam |
| **F1 / F2 / F3** | Top / Front / Side view (also clickable on-screen buttons) | Karam (HUD) + Azar (cameras) |
| **F4** | Perspective button: toggles first- and third-person, and returns from Top/Front/Side to normal navigation | Karam (HUD) + Azar (cameras) |
| **L** | Cycle light intensity and color | Mazen |
| **H** | Toggle the horror effect for the current scene | Karam (dispatch) + scene owner (effect) |
| **Esc** | Quit | Karam |

> On a Mac, F1–F4 need the **fn** key held down unless "Use F1, F2, etc. keys as standard function keys" is enabled. The on-screen buttons can also be clicked with the mouse, which the brief allows.

---

## 4. Tech stack and build

The stack is the same as Project 1, plus GLM and tinyobjloader. Everything is in `include/`, so the only thing to install is GLFW.

| Part | Library | Notes |
|---|---|---|
| Window and input | GLFW (`brew install glfw cmake`) | Same as P1 |
| OpenGL loader | `include/glad.c` | **OpenGL 4.1 core profile** (the highest macOS supports; satisfies "3.3 or later") |
| Math | GLM (`include/glm/`) | `#include <glm/glm.hpp>`, `<glm/gtc/matrix_transform.hpp>`, `<glm/gtc/type_ptr.hpp>` |
| Model loading | tinyobjloader (`include/tiny_obj_loader.h`) | **`.obj` + `.mtl` only** |
| Textures | stb_image (`include/stb_image.h`) | Same as P1 |
| HUD text | stb_easy_font (`include/stb_easy_font.h`) | Same as P1 |
| Audio | miniaudio (`include/miniaudio.h/.c`) | Same as P1 |

### Build and run
```sh
sh ./build-macos.sh               # build + run
sh ./build-macos.sh --build-only  # build only (also the VS Code default build task)
sh ./build-windows.sh             # Windows (Git Bash + MinGW + Ninja); GLFW from %USERPROFILE%/dev-libs/glfw or $GLFW_DIR
./build/HauntedHouse --selftest shots   # scripted tour: saves a screenshot per step into shots/, then exits
```

### Rules that keep the build working
- **Every `.cpp` under `src/` is compiled automatically** (a glob in CMakeLists). Add your files; you don't need to edit `CMakeLists.txt`. If CMake doesn't see a new file, re-run the build script.
- `STB_IMAGE_IMPLEMENTATION` and `TINYOBJLOADER_IMPLEMENTATION` are defined **only** in `src/vendor/third_party.cpp`. Never define them in your own files; just `#include` the headers.
- **Include OpenGL/GLFW through `#include "core/GL.h"`**: it includes GLAD before GLFW, the order they need.
- **Load files using the path macros. Never use relative paths:**
  ```cpp
  std::string(ASSET_DIR)  + "parlor/piano/piano.obj"
  std::string(SHADER_DIR) + "lit.vert"
  ```
- **Never push code that doesn't compile.** A submission with compile errors gets a zero. Run `--build-only` before every push.

### Getting models into the project
1. Download textured models from **Poly Haven** (CC0), **Sketchfab** (filter by "Downloadable" and check the license), **Quaternius**, **Kenney**, or **Mixamo** (player character).
2. If the model is `.fbx`, `.glb` or `.blend`, open it in **Blender** → File → Export → **Wavefront (.obj)** with "Write Materials" and "Path Mode: Copy" (or "Relative") turned on.
3. Put each model in its own folder: `assets/<scene>/<model>/model.obj`, plus `model.mtl` and the texture images.
4. Keep files small (under 20 MB each; GitHub rejects files over 100 MB). Decimate heavy models in Blender if needed.

---

## 5. Shared interfaces (the contract between members)

These are the **only** points where your code touches another member's code. Each owner creates their own files, but the **names and signatures below must match** so everything plugs together. To change something here, tell the group first and update this README.

### 5.1 Folder ownership

| Folder | Owner | Example files they will create |
|---|---|---|
| `include/core/`, `src/core/`, `src/main.cpp` | Karam | `Shader.h`, `Model.h`, `Transform.h`, `Scene.h`, `SceneManager.h`, `GameContext.h`, `Hud.h` |
| `include/player/`, `src/player/` | Azar | `Player.h`, `Camera.h`, `Interactable.h`, `InteractionSystem.h` |
| `include/lighting/`, `src/lighting/`, `shaders/lit.*` | Mazen | `Lights.h` (`LightSetup`) |
| `include/scenes/parlor/`, `src/scenes/parlor/`, `assets/parlor/` | Mazen | `ParlorScene.h`, plus one class per interactive object |
| `include/scenes/nursery/`, `src/scenes/nursery/`, `assets/nursery/` | Belal | `NurseryScene.h`, plus one class per interactive object |
| `include/audio/`, `src/audio/`, `assets/audio/` | Belal | `Audio.h` |
| `assets/player/` | Azar | Player model |
| `assets/hud/`, `assets/test/`, `shaders/hud.*`, `shaders/basic.*` | Karam | HUD shader, test models for the placeholder rooms |
| `CMakeLists.txt`, `build-macos.sh`, `src/vendor/` | Karam | Shared; talk to Karam before changing them |

**Don't edit another member's files.** Ask them, or open a PR and tag them.

### 5.2 Vertex layout and shader uniforms (Karam's `Model` ↔ Mazen's `lit` shader)
```glsl
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

uniform mat4 u_Model, u_View, u_Projection;
uniform sampler2D u_Diffuse;    // texture unit 0, bound by Model::draw
uniform vec3 u_Tint;            // default (1,1,1). Used for color-change interactions
uniform vec3 u_Emissive;        // default (0,0,0). Used for glowing objects
uniform vec3 u_ViewPos;         // camera position, for specular
// Light uniforms: defined by Mazen in LightSetup::upload() (see 5.5)
```

### 5.3 Core (Karam)
```cpp
struct Transform {                       // core/Transform.h
    glm::vec3 position{0}, rotationDeg{0}, scale{1};
    glm::mat4 matrix() const;            // T * Ry * Rx * Rz * S
};

class Shader {                           // core/Shader.h
public:
    Shader(const std::string& vertPath, const std::string& fragPath);
    void use() const;
    void setInt(const char*, int) const;    void setFloat(const char*, float) const;
    void setBool(const char*, bool) const;  void setVec3(const char*, const glm::vec3&) const;
    void setMat4(const char*, const glm::mat4&) const;
};

class Model {                            // core/Model.h  (tinyobjloader + stb_image)
public:
    explicit Model(const std::string& objPath);
    void draw(const Shader& s, const glm::mat4& model,
              glm::vec3 tint = glm::vec3(1), glm::vec3 emissive = glm::vec3(0)) const;
    glm::vec3 minBounds, maxBounds;      // in the model's local space
};

struct AABB { glm::vec3 min, max; };

struct GameContext {                     // core/GameContext.h, passed to scenes each frame
    Camera*  camera;   Player* player;   Audio* audio;
    bool     horror;   float   time;     // seconds since start
};

class Scene {                            // core/Scene.h
public:
    virtual ~Scene() = default;
    virtual const char* name() const = 0;
    virtual void load() = 0;                                   // load models once
    virtual void update(float dt, GameContext& ctx) = 0;       // animations + horror logic
    virtual void draw(const Shader& lit) = 0;                  // draw every model
    virtual void setHorror(bool on, GameContext& ctx) = 0;     // H pressed: start/stop effect
    virtual void onEnter(GameContext& ctx) {}                  // scene switched to
    virtual void onExit(GameContext& ctx)  {}                  // scene switched away from

    AABB walkArea;                         // player can't leave this (x/z)
    AABB roomBox;                          // whole room, used to frame Top/Front/Side views
    glm::vec3 spawnPos{0};  float spawnYawDeg = 0;
    LightSetup lights;                     // Mazen's type
    std::vector<Interactable*> interactables;  // exactly the 4 interactive objects
};
```
**Until your part is pushed:** `include/core/bridge/` uses your real header when it exists and an engine stand-in when it doesn't (see `include/core/bridge/README.md`), so `main` always compiles and runs. No changes are needed when your files land: just keep the names and signatures from this section.

**Main loop order (Karam):** input → `player.processInput` (skipped while `interaction.busy()`) → `camera.follow` → `interaction.update` → `scene->update` → set the flashlight (`lights.spot`) to the camera position and direction → `lights.update(dt)` → `lights.upload(lit)` → `scene->draw(lit)` → draw the player → `hud.draw`.

### 5.4 Player, camera and interaction (Azar)
```cpp
enum class CameraMode { FirstPerson, ThirdPerson, Top, Front, Side };

class Camera {                           // player/Camera.h
public:
    glm::mat4 view() const;  glm::mat4 projection(float aspect) const;
    glm::vec3 position() const;  glm::vec3 front() const;
    void setMode(CameraMode m);   CameraMode mode() const;
    void togglePerspective();     // FP <-> TP; from Top/Front/Side returns to normal nav
    void frameScene(const AABB& roomBox);   // used by Top/Front/Side
    void follow(const Player& p, float dt);  // called every frame by the main loop: place the camera from the player
    // Horror tools, used by Mazen and Belal in their scenes:
    void setShake(float amplitude, float frequency);   // 0 = off
    void setRoll(float degrees);
    void setFovOffset(float degrees);
};

class Player {                           // player/Player.h
public:
    void processInput(GLFWwindow* w, float dt, const AABB& walkArea);  // WASD + arrows
    void draw(const Shader& lit) const;  // hidden in first person
    glm::vec3 position; float yawDeg, pitchDeg;
};

class Interactable {                     // player/Interactable.h. Scene owners subclass it
public:
    virtual ~Interactable() = default;
    std::string name;
    Model*     model = nullptr;
    Transform  base;                     // initial state (reset() returns here)
    Transform  current;                  // what is drawn
    glm::vec3  tint{1}, emissive{0};
    float      range = 2.0f;             // max distance from player (m)
    float      maxAngleDeg = 30.0f;      // max angle between view dir and dir to object
    glm::vec3  focusCamPos, focusCamTarget;  // camera during interaction (object fills the view)
    float      duration = 3.0f;          // seconds the interaction plays

    virtual void animate(float t, float dt) = 0;   // t goes 0 -> duration
    virtual void reset() { current = base; tint = glm::vec3(1); emissive = glm::vec3(0); }
    virtual void horrorIdle(float dt) {}           // slow self-animation in horror mode
    void draw(const Shader& s) const { model->draw(s, current.matrix(), tint, emissive); }
};

class InteractionSystem {                // player/InteractionSystem.h
public:
    bool tryInteract(const Player&, Camera&, Scene&);  // E pressed. false if nothing in range+angle
    void update(float dt, Camera&);      // fly-in -> animate -> fly-out -> reset()
    bool busy() const;                   // true while an interaction is playing (lock movement)
    Interactable* nearby(const Player&, const Scene&) const;  // for the HUD "Press E" prompt
};
```

### 5.5 Lighting (Mazen)
```cpp
struct DirLight   { glm::vec3 direction, color; float intensity; };
struct PointLight { glm::vec3 position, color;  float intensity, range; };
struct SpotLight  { glm::vec3 position, direction, color; float intensity, innerDeg, outerDeg; };

struct LightSetup {                      // lighting/Lights.h
    float ambient = 0.05f;
    DirLight dir;                        // moonlight
    std::vector<PointLight> points;      // max 4 (fireplace, candles, lamp...)
    SpotLight spot;                      // player's flashlight (Karam updates it from the camera)

    void update(float dt);               // automatic effects (candle flicker etc.)
    void upload(const Shader& lit) const;
    void cycleIntensity();               // L key

    // Horror tools, used by Mazen and Belal in their scenes:
    void setDim(float factor);           // 1 = normal, 0 = dark
    void setTint(glm::vec3 color);       // multiplies every light color
    void setFlicker(float rate);         // 0 = off
};
```

### 5.6 Audio (Belal)
```cpp
class Audio {                            // audio/Audio.h  (miniaudio)
public:
    bool init();
    void play(const std::string& name);              // one-shot, e.g. "footstep"
    void loop(const std::string& name, bool on);     // e.g. "horror_parlor"
};
```
Sound names map to `assets/audio/<name>.mp3`. Agreed names: `footstep`, `boundary`, `view_change`, `scene_switch`, `interact_<object>`, `horror_parlor`, `horror_nursery`, `ambience`.

---

## 6. Rules for scenes (Mazen and Belal)

Your scene must meet all of these, whatever theme you choose:

- [ ] **At least 8 imported models**, all textured (flat colors don't count), each placed with its own `Transform`
- [ ] **No repeated models**, either within your scene **or between the two scenes**. That includes the same `.obj` with a different texture. Write your models in the table below before downloading them.
- [ ] Looks **realistic and coherent**, not a random arrangement of objects
- [ ] A **floor** (ground surface), walls, and a `walkArea` so the player can't leave on any side
- [ ] **Exactly 4 interactive objects**, each with its own `range`, `maxAngleDeg`, `focusCamPos/Target`, and a visible response. **Use different animation types** (rotation, translation, scaling, color/emissive). After the interaction, `reset()` returns the object to its initial state.
- [ ] **3 lights in your scene: directional + point + spotlight** (the flashlight), each clearly visible on the textured models
- [ ] **A horror effect (H) designed by you**, which must include **all three**:
  1. **Camera movement**, using `camera.setShake / setRoll / setFovOffset`
  2. **Light effects and animation**, using `lights.setDim / setTint / setFlicker` or by moving lights yourself
  3. **Objects animating on their own**, using each `Interactable::horrorIdle()` and/or other models
- [ ] Choose your horror sound and interaction sounds and give the files to Belal (`assets/audio/`)

### Model registry (fill in to avoid duplicates)

These are suggestions; the owner can change them.

| Parlor (Mazen) | Interactive? | Nursery (Belal) | Interactive? |
|---|---|---|---|
| Fireplace | | Crib | |
| Armchair / sofa | | Rocking horse | |
| Rocking chair | ✅ rocks (rotation) | Music box | ✅ ballerina spins (rotation) |
| Grand piano | ✅ lid opens, keys glow (rotation + emissive) | Teddy bear | ✅ grows huge (scaling) |
| Grandfather clock | ✅ shakes forward (translation) | Toy chest | ✅ lid opens, doll rises (translation) |
| Portrait painting | ✅ turns blood-red (color) | Standing mirror | ✅ glass turns red and pulses (color) |
| Bookshelf | | Wardrobe | |
| Chandelier | | Child's bed | |
| Coffee table | | Night lamp | |
| Rug | | Toy blocks / doll | |

### Horror ideas (starting points only)
- **Parlor:** a heartbeat-like camera tremble; candles die one by one; the fireplace turns green; the chandelier sways and moves its point light; the rocking chair rocks and the clock hands spin on their own.
- **Nursery:** slow camera roll; the night lamp pulses red; the flashlight sputters; the crib rocks, the music box plays and spins, toys slide across the floor.

---

## 7. Detailed tasks

### Karam: engine, rendering and integration lead
- [x] `src/main.cpp`: GLFW window (4.1 core, forward-compatible), GLAD, depth test, the game loop with `deltaTime`, and Esc to quit
- [x] `Shader` (load from files in `shaders/`, report compile/link errors clearly)
- [x] `Model`: tinyobjloader → VAO/VBO (layout from 5.2); diffuse texture from the `.mtl` via stb_image; a fallback white texture; compute bounds
- [x] `Transform`, `AABB`, `GameContext`, and the `Scene` base class, **pushed on day 1** (others depend on them)
- [x] `shaders/basic.vert/.frag`: a temporary unlit textured shader, so everyone can test before Mazen's `lit` shader is ready
- [x] `SceneManager`: owns both scenes, keys **1/2** switch at any time, calls `onExit/onEnter`, puts the player at `spawnPos`
- [x] Key dispatch: **E** → `interaction.tryInteract`, **F1–F4** → camera modes, **H** → `scene->setHorror(!horror)`, **L** → `lights.cycleIntensity()`
- [x] **HUD**: 4 on-screen buttons (Top, Front, Side, Perspective) drawn as 2D quads with labels; mouse click and F-keys both work; the active view is highlighted. Also show the scene name, and a "Press E" prompt when `interaction.nearby()` finds something.
- [ ] Merge everyone's work daily and keep `main` compiling at all times
- [ ] Final submission: zip **only the `.h/.cpp/.c` files** (no assets) as `[Team name]-[Member name].zip`; upload to Drive and grant access

### Azar: player, camera and interaction system
- [ ] Player model (human investigator, e.g. from Mixamo, exported to `.obj`) in `assets/player/`
- [ ] Movement: **W/S/A/D** relative to facing, **arrow keys** for yaw and pitch (pitch clamped), **time-based** (speed × `dt`)
- [ ] Boundaries: clamp the player inside `scene.walkArea` (play the `boundary` sound when hitting the edge)
- [ ] **First-person** camera (eye height about 1.7 m, player model hidden) and **third-person** over-the-shoulder camera (the player's upper body visible)
- [ ] **Top / Front / Side** views that frame the whole `roomBox`; **the player can still move in these views**; F4 returns to normal navigation
- [ ] `Interactable` base class and `InteractionSystem`, **pushed by Tuesday**:
  - E only works if the object is within `range` **and** `maxAngleDeg` of the view direction; otherwise nothing happens
  - Pick the nearest valid object → smoothly fly the camera to `focusCamPos/Target` → call `animate(t, dt)` for `duration` seconds → fly back → call `reset()` → back to normal navigation
  - Lock movement while `busy()`
- [ ] Camera horror tools: `setShake`, `setRoll`, `setFovOffset`, **pushed by Tuesday** (both scenes depend on them)

### Mazen: Scene 1 (Parlor) and the lighting system
- [ ] **Lighting first (by Tuesday; Belal's scene depends on it):** `LightSetup`, `shaders/lit.vert/.frag` (Phong or Blinn-Phong with textures, `u_Tint`, `u_Emissive`), directional + up to 4 point lights + spotlight with smooth cone edges, attenuation, automatic flicker, `cycleIntensity()` on L, `setDim/setTint/setFlicker`
- [ ] `ParlorScene : Scene`: 8+ textured models in a believable living-room layout, floor, walls, ceiling, `walkArea`, `roomBox`, `spawnPos`
- [ ] Parlor lights: moonlight (directional) + fireplace or candles (point, flickering) + flashlight (spot)
- [ ] 4 `Interactable` subclasses with **different animation types**
- [ ] The Parlor horror effect (camera + lights + objects)
- [ ] Give your sounds to Belal

### Belal: Scene 2 (Nursery), audio and video
- [ ] `NurseryScene : Scene`: 8+ textured models in a believable bedroom layout, **none repeated from the Parlor**, floor, walls, `walkArea`, `roomBox`, `spawnPos`
- [ ] Nursery lights: directional + point (night lamp) + flashlight (spot), using Mazen's `LightSetup`
- [ ] 4 `Interactable` subclasses with **different animation types**
- [ ] The Nursery horror effect (camera + lights + objects)
- [ ] `Audio` (miniaudio, same as P1) with **5+ different sounds** (bonus): footsteps, interactions, boundary hit, scene switch or view change, horror ambience. Hook them into the agreed events.
- [ ] **Video (2–5 min, with voiceover)**, in this order:
  1. University name and logo
  2. Course name and semester
  3. Project name
  4. All 4 students' names
  5. Gameplay: game description, aim, how to play, both scenes, all 8 interactions, the 4 views, FP/TP, lights, horror in both scenes
  6. Thank you
  - Each member can narrate the part they built. The video may be published online, so make it polished.

---

## 8. Timeline

| Day | Goal |
|---|---|
| **Mon Dec 7** | Read this README. Karam pushes `Shader`, `Model`, `Transform`, `Scene`, `GameContext` + a window that draws one textured model with `basic` shader. Everyone starts collecting models. Mazen and Belal fill in the model registry. |
| **Tue Dec 8** | Azar: `Interactable` + camera horror tools pushed. Mazen: `LightSetup` + `lit` shader pushed. Scenes start getting built with real models. |
| **Wed Dec 9** | Both scenes fully furnished; interactions working; HUD; first- and third-person cameras; views. |
| **Thu Dec 10** | **Feature freeze.** Horror effects done in both scenes; audio hooked in; full integration on `main`. |
| **Fri Dec 11** | Bug fixes and polish; go through the checklist in §9 together; **record gameplay**. |
| **Sat Dec 12** | Edit the video; test a fresh clone on another laptop; **submit by afternoon**. |

---

## 9. Final requirements checklist

| Requirement | Owner | ✔ |
|---|---|---|
| OpenGL 3.3+ core, our own vertex and fragment shaders | Karam, Mazen | ☐ |
| Models loaded from `.obj`, all textured, each with its own model matrix | Karam, Mazen, Belal | ☐ |
| Ground surface + boundaries on all 4 sides in both scenes | Azar, Mazen, Belal | ☐ |
| 2 scenes, 8+ models each, no repeated models anywhere | Mazen, Belal | ☐ |
| 4 interactive objects per scene, multiple animation types | Mazen, Belal | ☐ |
| Per-object range + viewing angle; E does nothing when out of range | Azar | ☐ |
| Camera flies to the object's preset view (object fills the view), then returns; object resets | Azar | ☐ |
| Player model; first-person and third-person cameras | Azar | ☐ |
| W/A/S/D + arrows + E; movement is time-based | Azar | ☐ |
| Switch scenes with a key at any time, in any order | Karam | ☐ |
| 4 on-screen buttons: Top / Front / Side / Perspective; each frames the whole scene; player can move in every view; return to navigation | Karam, Azar | ☐ |
| 3 light types (directional, point, spot) computed in shaders, clearly visible | Mazen | ☐ |
| Light intensity/color changes by key (L) and automatically (flicker) | Mazen | ☐ |
| Horror toggle (H) in both scenes: camera movement + light effects + object animation | Mazen (Parlor), Belal (Nursery), Azar (camera tools) | ☐ |
| Bonus: 5+ sound effects | Belal | ☐ |
| Video 2–5 min, required order, voiceover | Belal (+ everyone) | ☐ |
| Compiles on a fresh clone; zip contains only code; correct file name | Karam | ☐ |

---

## 10. Git workflow

- Work on your own branch: `karam/engine`, `azar/player`, `mazen/parlor`, `belal/nursery`.
- **Pull `main` and merge it into your branch every day.** Run `sh ./build-macos.sh --build-only` before pushing.
- Open a PR into `main`; Karam merges. Never force-push to `main`.
- Don't commit `build/` (it's already in `.gitignore`).
