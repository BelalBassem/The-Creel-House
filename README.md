# Haunted House: DMET 502 Project 2 (3D World Navigation)

**German University in Cairo · DMET 502 Computer Graphics · Winter 2026**
**Team:** Karam · Azar · Mazen · Belal
**Deadline:** Saturday, December 12, 2026 @ 11:59 PM. **Plan to submit on Saturday afternoon, not at 11:58 PM.**

---

## 1. The game

You play a paranormal investigator exploring an abandoned house at night with a flashlight. The house has two rooms, and you can switch between them at any time. You walk around, inspect the objects inside, and see what reacts. Press **H** and the house shows its true face: each room has its own horror effect.

|                   | Scene 1: **The Living Room**                                            | Scene 2: **The Attic**                                    |
| ----------------- | ----------------------------------------------------------------------------- | --------------------------------------------------------------- |
| Owner             | **Mazen**                                                               | **Belal**                                                 |
| Idea              | An old living room with a fireplace, piano, portraits and a grandfather clock | A stranger things themed attic with eerie stranger things props |
| Horror effect (H) | Mazen designs it                                                              | Belal designs it                                                |

> **Mazen and Belal own their scenes completely.** They can change anything about their scene: models, layout, interactions, horror effect, even the whole theme. Their only obligations are the scene rules in §6 and the shared interfaces in §5.

**Aim of the game (for the video voiceover):** explore both rooms, find and trigger all 8 interactive objects (4 per room), and survive the horror mode.

---

## 2. Team and responsibilities (summary)

| Member          | Role                                   | Owns                                                                                                                                                                                                                          |
| --------------- | -------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Karam** | Engine, rendering and integration lead | Window and game loop, `Shader`, `Model` (OBJ + textures), `Transform`, `Scene` base class, `SceneManager`, key dispatch, HUD buttons, builds and merges, final zip submission                                       |
| **Azar**  | Player, camera and interaction system  | Player model, movement and boundaries, first- and third-person cameras, Top/Front/Side views, `Interactable` base class, `InteractionSystem` (range, angle, camera fly-to, reset), camera horror tools (shake, roll, FOV) |
| **Mazen** | Scene 1 (Living Room) and lighting     | `LivingScene` (8+ models, 4 interactions, its horror effect), the lighting system shared by both scenes (`LightSetup`, `lit` shader, flicker, L key, horror light tools)                                                |
| **Belal** | Scene 2 (Attic), audio and video | `AtticScene` (8+ models, 4 interactions, its horror effect), `Audio` (miniaudio, 5+ sounds), video recording and editing |

Detailed task lists are in §7.

---

## 3. Controls

| Key                    | Action                                                                                                    | Implemented by                          |
| ---------------------- | --------------------------------------------------------------------------------------------------------- | --------------------------------------- |
| **W / S**        | Move forward / backward (time-based)                                                                      | Azar                                    |
| **A / D**        | Move left / right                                                                                         | Azar                                    |
| **Arrow keys**   | Turn the view left, right, up, down                                                                       | Azar                                    |
| **E**            | Interact with the nearest object (only works within that object's range and viewing angle)                | Azar                                    |
| **1 / 2** | Switch to the Living Room / Attic (works at any time) | Karam |
| **F1 / F2 / F3** | Top / Front / Side view (also clickable on-screen buttons)                                                | Karam (HUD) + Azar (cameras)            |
| **F4**           | Perspective button: toggles first- and third-person, and returns from Top/Front/Side to normal navigation | Karam (HUD) + Azar (cameras)            |
| **L**            | Cycle light intensity and color                                                                           | Mazen                                   |
| **H**            | Toggle the horror effect for the current scene                                                            | Karam (dispatch) + scene owner (effect) |
| **Esc**          | Quit                                                                                                      | Karam                                   |

> On a Mac, F1–F4 need the **fn** key held down unless "Use F1, F2, etc. keys as standard function keys" is enabled. The on-screen buttons can also be clicked with the mouse, which the brief allows.

---

## 4. Tech stack and build

The stack is the same as Project 1, plus GLM and Assimp. Install GLFW and CMake 3.22 or later. CMake can use an installed Assimp on macOS. Otherwise, the first build downloads and builds Assimp with the OBJ importer.

The Lab 4 template's Assimp 6.0.5 headers are in `include/assimp/`. The game builds against the headers and library from the same platform-specific Assimp package selected by CMake.

| Part             | Library                                     | Notes                                                                                      |
| ---------------- | ------------------------------------------- | ------------------------------------------------------------------------------------------ |
| Window and input | GLFW (`brew install glfw cmake`)          | Same as P1                                                                                 |
| OpenGL loader    | `include/glad.c`                          | **OpenGL 4.1 core profile** (the highest macOS supports; satisfies "3.3 or later")   |
| Math             | GLM (`include/glm/`)                      | `#include <glm/glm.hpp>`, `<glm/gtc/matrix_transform.hpp>`, `<glm/gtc/type_ptr.hpp>` |
| Model loading    | Assimp                                      | **`.obj` + `.mtl`** with external diffuse images                                 |
| Textures         | stb_image (`include/stb_image.h`)         | Same as P1                                                                                 |
| HUD text         | stb_easy_font (`include/stb_easy_font.h`) | Same as P1                                                                                 |
| Audio            | miniaudio (`include/miniaudio.h/.c`)      | Same as P1                                                                                 |

### Build and run

```sh
sh ./build-macos.sh
sh ./build-macos.sh --build-only
sh ./build-windows.sh
./build/HauntedHouse --selftest shots
```

### Rules that keep the build working

- **Every `.cpp` under `src/` is compiled automatically** (a glob in CMakeLists). Add your files; you don't need to edit `CMakeLists.txt`. If CMake doesn't see a new file, re-run the build script.
- `src/app/Model.cpp` compiles the `stb_image` implementation. Other source files can use `stb_image.h` with a regular include.
- **Include OpenGL/GLFW through `#include "app/GL.h"`**: it includes GLAD before GLFW, the order they need.
- **Load assets and shaders using paths relative to the project root.** The build scripts start the game from that directory.
  ```cpp
  "assets/living/piano/piano.obj"
  "shaders/lit.vert"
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

Game headers live in `include/app/` and C++ source files live in `src/app/`.

| Files or component | Owner | Assets or shaders |
|---|---|---|
| `main.cpp`, `Game`, `Shader`, `Model`, `Transform`, `Scene`, `SceneManager`, `GameContext`, `Hud` | Karam | `assets/hud/`, `assets/test/`, `shaders/hud.*`, `shaders/basic.*` |
| `Player`, `Camera`, `Interactable`, `InteractionSystem` | Azar | `assets/player/` |
| `Lights`, `LivingScene`, `LivingInteractables` | Mazen | `assets/living/`, `shaders/lit.*` |
| `AtticScene`, `Audio` | Belal | `assets/attic/`, `assets/audio/` |
| `CMakeLists.txt`, `build-macos.sh` | Karam | Shared build configuration |

**Don't edit another member's files.** Ask them, or open a PR and tag them.

### 5.2 Vertex layout and shader uniforms (Karam's `Model` ↔ Mazen's `lit` shader)

```glsl
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

uniform mat4 u_Model, u_View, u_Projection;
uniform sampler2D u_Diffuse;
uniform vec3 u_Tint;
uniform vec3 u_Emissive;
uniform vec3 u_ViewPos;
```

### 5.3 Core (Karam)

```cpp
struct Transform {
    glm::vec3 position{0}, rotationDeg{0}, scale{1};
    glm::mat4 matrix() const;
};

class Shader {
public:
    Shader(const std::string& vertPath, const std::string& fragPath);
    void use() const;
    void setInt(const char*, int) const;    void setFloat(const char*, float) const;
    void setBool(const char*, bool) const;  void setVec3(const char*, const glm::vec3&) const;
    void setMat4(const char*, const glm::mat4&) const;
};

class Model {
public:
    explicit Model(const std::string& objPath);
    void draw(const Shader& s, const glm::mat4& model,
              glm::vec3 tint = glm::vec3(1), glm::vec3 emissive = glm::vec3(0)) const;
    glm::vec3 minBounds, maxBounds;
};

struct AABB { glm::vec3 min, max; };

struct GameContext {
    Camera*  camera;   Player* player;   Audio* audio;
    bool     horror;   float   time;
};

class Scene {
public:
    virtual ~Scene() = default;
    virtual const char* name() const = 0;
    virtual void load() = 0;
    virtual void update(float dt, GameContext& ctx) = 0;
    virtual void draw(const Shader& lit) = 0;
    virtual void setHorror(bool on, GameContext& ctx) = 0;
    virtual void onEnter(GameContext& ctx) {}
    virtual void onExit(GameContext& ctx)  {}

    AABB walkArea;
    AABB roomBox;
    glm::vec3 spawnPos{0};  float spawnYawDeg = 0;
    LightSetup lights;
    std::vector<Interactable*> interactables;
};
```

`Game.cpp` registers `LivingScene` as scene 1 and `AtticScene` as scene 2. Include shared headers through `app/`.

**Main loop order (Karam):** input → `player.processInput` (skipped while `interaction.busy()`) → `camera.follow` → `interaction.update` → `scene->update` → set the flashlight (`lights.spot`) to the camera position and direction → `lights.update(dt)` → `lights.upload(lit)` → `scene->draw(lit)` → draw the player → `hud.draw`.

### 5.4 Player, camera and interaction (Azar)

```cpp
enum class CameraMode { FirstPerson, ThirdPerson, Top, Front, Side };

class Camera {
public:
    glm::mat4 view() const;  glm::mat4 projection(float aspect) const;
    glm::vec3 position() const;  glm::vec3 front() const;
    void setMode(CameraMode m);   CameraMode mode() const;
    void togglePerspective();
    void frameScene(const AABB& roomBox);
    void follow(const Player& p, float dt);
    void setShake(float amplitude, float frequency);
    void setRoll(float degrees);
    void setFovOffset(float degrees);
};

class Player {
public:
    void processInput(GLFWwindow* w, float dt, const AABB& walkArea);
    void draw(const Shader& lit) const;
    glm::vec3 position; float yawDeg, pitchDeg;
};

class Interactable {
public:
    virtual ~Interactable() = default;
    std::string name;
    Model*     model = nullptr;
    Transform  base;
    Transform  current;
    glm::vec3  tint{1}, emissive{0};
    float      range = 2.0f;
    float      maxAngleDeg = 30.0f;
    glm::vec3  focusCamPos, focusCamTarget;
    float      duration = 3.0f;

    virtual void animate(float t, float dt) = 0;
    virtual void reset() { current = base; tint = glm::vec3(1); emissive = glm::vec3(0); }
    virtual void horrorIdle(float dt) {}
    void draw(const Shader& s) const { model->draw(s, current.matrix(), tint, emissive); }
};

class InteractionSystem {
public:
    bool tryInteract(const Player&, Camera&, Scene&);
    void update(float dt, Camera&);
    bool busy() const;
    Interactable* nearby(const Player&, const Scene&) const;
};
```

### 5.5 Lighting (Mazen)

```cpp
struct DirLight   { glm::vec3 direction, color; float intensity; };
struct PointLight { glm::vec3 position, color;  float intensity, range; };
struct SpotLight  { glm::vec3 position, direction, color; float intensity, innerDeg, outerDeg; };

struct LightSetup {
    float ambient = 0.05f;
    DirLight dir;
    std::vector<PointLight> points;
    SpotLight spot;

    void update(float dt);
    void upload(const Shader& lit) const;
    void cycleIntensity();

    void setDim(float factor);
    void setTint(glm::vec3 color);
    void setFlicker(float rate);
};
```

### 5.6 Audio (Belal)

```cpp
class Audio {
public:
    virtual ~Audio() = default;
    virtual bool init() = 0;
    virtual void play(const std::string& name) = 0;
    virtual void loop(const std::string& name, bool on) = 0;
};
```

`GameContext::audio` is null until a playback implementation is wired in. Sound names map to `assets/audio/<name>.mp3`. Agreed names are `footstep`, `boundary`, `view_change`, `scene_switch`, `interact_<object>`, `horror_living`, `horror_attic`, and `ambience`.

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

| Living Room (Mazen) | Interactive?                                  | Attic (Belal)       | Interactive?                  |
| ------------------- | --------------------------------------------- | ----------------- | -------------------------------------- |
| Fireplace           |                                               | Attic scan         |                               |
| Armchair / sofa     |                                               | Old bookshelf      |                               |
| Rocking chair       | ✅ rocks (rotation)                           | Floor fan          |                               |
| Grand piano         | ✅ lid opens, keys glow (rotation + emissive) | Soviet CRT TV      | Screen lights up (emissive)    |
| Grandfather clock   | ✅ shakes forward (translation)               | Vecna              | Rises (translation)           |
| Portrait painting   | ✅ turns blood-red (color)                    | Upside Down portal |                               |
| Bookshelf           |                                               | Walkie-talkie      |                               |
| Chandelier          |                                               | Vintage radio      |                               |
| Coffee table        |                                               |                    |                               |
| Rug                 |                                               |                    |                               |

### Horror ideas (starting points only)

- **Living Room:** a heartbeat-like camera tremble; candles die one by one; the fireplace turns green; the chandelier sways and moves its point light; the rocking chair rocks and the clock hands spin on their own.
- **Attic:** a slow camera roll, a pulsing red light, TV static, and Vecna rising near the portal.

---

## 7. Detailed tasks

### Karam: engine, rendering and integration lead

- [X] `src/app/main.cpp` starts the game. `Game.cpp` handles the GLFW window (4.1 core, forward-compatible), GLAD, depth test, the game loop with `deltaTime`, and Esc to quit.
- [X] `Shader` (load from files in `shaders/`, report compile/link errors clearly)
- [X] `Model`: Assimp → VAO/VBO/EBO (layout from 5.2); diffuse texture from the `.mtl` via stb_image; a fallback white texture; compute bounds
- [X] `Transform`, `AABB`, `GameContext`, and the `Scene` base class, **pushed on day 1** (others depend on them)
- [X] `shaders/basic.vert/.frag`: a temporary unlit textured shader, so everyone can test before Mazen's `lit` shader is ready
- [X] `SceneManager`: owns both scenes, keys **1/2** switch at any time, calls `onExit/onEnter`, puts the player at `spawnPos`
- [X] Key dispatch: **E** → `interaction.tryInteract`, **F1–F4** → camera modes, **H** → `scene->setHorror(!horror)`, **L** → `lights.cycleIntensity()`
- [X] **HUD**: 4 on-screen buttons (Top, Front, Side, Perspective) drawn as 2D quads with labels; mouse click and F-keys both work; the active view is highlighted. Also show the scene name, and a "Press E" prompt when `interaction.nearby()` finds something.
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

### Mazen: Scene 1 (Living Room) and the lighting system

- [ ] **Lighting first (by Tuesday; Belal's scene depends on it):** `LightSetup`, `shaders/lit.vert/.frag` (Phong or Blinn-Phong with textures, `u_Tint`, `u_Emissive`), directional + up to 4 point lights + spotlight with smooth cone edges, attenuation, automatic flicker, `cycleIntensity()` on L, `setDim/setTint/setFlicker`
- [ ] `LivingScene : Scene`: 8+ textured models in a believable living-room layout, floor, walls, ceiling, `walkArea`, `roomBox`, `spawnPos`
- [ ] Living Room lights: moonlight (directional) + fireplace or candles (point, flickering) + flashlight (spot)
- [ ] 4 `Interactable` subclasses with **different animation types**
- [ ] The Living Room horror effect (camera + lights + objects)
- [ ] Give your sounds to Belal

### Belal: Scene 2 (Attic), audio and video

- [ ] `AtticScene : Scene`: 8+ textured models in a believable attic layout, **none repeated from the Living Room**, floor, walls, `walkArea`, `roomBox`, `spawnPos`
- [ ] Attic lights: directional + point + flashlight (spot), using Mazen's `LightSetup`
- [ ] 4 `Interactable` subclasses with **different animation types**
- [ ] The Attic horror effect (camera + lights + objects)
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

| Day                  | Goal                                                                                                                                                                                                                                           |
| -------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Mon Dec 7**  | Read this README. Karam pushes `Shader`, `Model`, `Transform`, `Scene`, `GameContext` + a window that draws one textured model with `basic` shader. Everyone starts collecting models. Mazen and Belal fill in the model registry. |
| **Tue Dec 8**  | Azar: `Interactable` + camera horror tools pushed. Mazen: `LightSetup` + `lit` shader pushed. Scenes start getting built with real models.                                                                                               |
| **Wed Dec 9**  | Both scenes fully furnished; interactions working; HUD; first- and third-person cameras; views.                                                                                                                                                |
| **Thu Dec 10** | **Feature freeze.** Horror effects done in both scenes; audio hooked in; full integration on `main`.                                                                                                                                   |
| **Fri Dec 11** | Bug fixes and polish; go through the checklist in §9 together; **record gameplay**.                                                                                                                                                     |
| **Sat Dec 12** | Edit the video; test a fresh clone on another laptop; **submit by afternoon**.                                                                                                                                                           |

---

## 9. Final requirements checklist

| Requirement                                                                                                                             | Owner                                                     | ✔ |
| --------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------- | -- |
| OpenGL 3.3+ core, our own vertex and fragment shaders                                                                                   | Karam, Mazen                                              | ☐ |
| Models loaded from `.obj`, all textured, each with its own model matrix                                                               | Karam, Mazen, Belal                                       | ☐ |
| Ground surface + boundaries on all 4 sides in both scenes                                                                               | Azar, Mazen, Belal                                        | ☐ |
| 2 scenes, 8+ models each, no repeated models anywhere                                                                                   | Mazen, Belal                                              | ☐ |
| 4 interactive objects per scene, multiple animation types                                                                               | Mazen, Belal                                              | ☐ |
| Per-object range + viewing angle; E does nothing when out of range                                                                      | Azar                                                      | ☐ |
| Camera flies to the object's preset view (object fills the view), then returns; object resets                                           | Azar                                                      | ☐ |
| Player model; first-person and third-person cameras                                                                                     | Azar                                                      | ☐ |
| W/A/S/D + arrows + E; movement is time-based                                                                                            | Azar                                                      | ☐ |
| Switch scenes with a key at any time, in any order                                                                                      | Karam                                                     | ☐ |
| 4 on-screen buttons: Top / Front / Side / Perspective; each frames the whole scene; player can move in every view; return to navigation | Karam, Azar                                               | ☐ |
| 3 light types (directional, point, spot) computed in shaders, clearly visible                                                           | Mazen                                                     | ☐ |
| Light intensity/color changes by key (L) and automatically (flicker)                                                                    | Mazen                                                     | ☐ |
| Horror toggle (H) in both scenes: camera movement + light effects + object animation                                                    | Mazen (Living Room), Belal (Attic), Azar (camera tools) | ☐ |
| Bonus: 5+ sound effects                                                                                                                 | Belal                                                     | ☐ |
| Video 2–5 min, required order, voiceover                                                                                               | Belal (+ everyone)                                        | ☐ |
| Compiles on a fresh clone; zip contains only code; correct file name                                                                    | Karam                                                     | ☐ |

---

## 10. Git workflow

- Work on your own branch: `karam/engine`, `azar/player`, `mazen/living`, `belal/attic`.
- **Pull `main` and merge it into your branch every day.** Run `sh ./build-macos.sh --build-only` before pushing.
- Open a PR into `main`; Karam merges. Never force-push to `main`.
- Don't commit `build/` (it's already in `.gitignore`).
