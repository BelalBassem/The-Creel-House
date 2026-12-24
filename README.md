# 🏚️ Haunted House – The Creel House

A **3D interactive horror experience inspired by Stranger Things**, developed in **C++ using modern OpenGL**, where players explore a haunted house inspired by the Creel House, interact with supernatural objects, and experience the transition between the normal world and the Upside Down.

---

## 🎮 Game Description

In **Haunted House**, players explore two interactive 3D environments inspired by the supernatural atmosphere of Stranger Things.

The player can navigate through the house, inspect objects, trigger unique animations, switch between different camera perspectives, and activate Horror Mode to experience supernatural changes within the environment.

Each room features its own collection of interactive objects, dynamic lighting, environmental animations, and atmospheric sound effects.

---

## ✨ Features

- 🏚️ Two fully modeled 3D environments
- 🌌 Normal and Horror modes
- 🎥 Five different camera perspectives
- 🕹️ Interactive player movement and navigation
- 🚶 Animated 3D player character
- 👻 Eight interactive objects with unique animations
- 💡 Dynamic lighting and adjustable spotlight intensity
- ⚡ Flickering lights and supernatural environmental effects
- 🎞️ Cinematic camera transitions during object interactions
- 🔊 Background music and environmental sound effects
- 📐 Room boundary collision handling
- 🖥️ Interactive Heads-Up Display (HUD)

---

## 🏠 Game Environments

### 🛋️ Scene I – The Living Room

The living room represents the traditional interior of a haunted house, featuring antique furniture, supernatural objects, and warm atmospheric lighting.

The environment includes:

- Rocking Chair
- Grandfather Clock
- Gothic Statue
- Portrait Painting
- Chandelier
- Sofa
- Coffee Table
- Cabinet

When Horror Mode is activated, the environment becomes darker, the lighting changes, objects begin moving independently, and the chandelier starts swinging.

### 🕷️ Scene II – The Attic

The attic represents the supernatural side of the Creel House, featuring Vecna and a portal inspired by the Upside Down.

The environment includes:

- Vecna
- Upside Down Portal
- Floor Fan
- Walkie-Talkie
- Vintage Radio
- CRT Television
- Bookshelf
- Fireplace

In Horror Mode, the attic experiences flickering lights, supernatural illumination, camera shaking, and the levitation of Vecna.

---

## 👻 Interactive Objects

Each environment contains four interactive objects, with each object demonstrating a different transformation, animation, or graphical effect.

### Scene I – Living Room

| Object | Interaction | Graphics Concept |
| --- | --- | --- |
| Rocking Chair | Rocks backwards and forwards | Rotation |
| Grandfather Clock | Shakes and moves from its original position | Translation |
| Gothic Statue | Expands and contracts | Scaling |
| Portrait Painting | Changes color and emits a red glow | Color Transformation & Emission |

### Scene II – Attic

| Object | Interaction | Graphics Concept |
| --- | --- | --- |
| Upside Down Portal | Pulsates with supernatural illumination | Emissive Lighting |
| Vecna | Performs a vertical movement animation | Translation |
| Floor Fan | Rotates its head from side to side | Rotation |
| Walkie-Talkie | Performs a complete rotation while vibrating | Rotation & Translation |

When the player approaches an interactive object and looks towards it, an interaction prompt appears.

Pressing **E** initiates a smooth camera transition towards the object, plays its animation, and returns the camera to its previous perspective.

---

## 🌌 Horror Mode

Horror Mode transforms the atmosphere of each environment through a combination of graphical, mathematical, and audio effects.

### Living Room

- Green-tinted environmental lighting
- Flickering lights
- Swinging chandelier
- Automatically rocking chair
- Shaking grandfather clock
- Pulsating gothic statue
- Glowing red portrait
- Camera shaking and rolling
- Dynamic field-of-view adjustment

### Attic

- Periodic lighting blackouts
- Pulsating portal illumination
- Continuous levitation of Vecna
- Camera shaking
- Horror-themed background audio

Horror Mode can be activated or deactivated at any time by pressing **H**.

---

## 🎥 Camera System

The project implements five different camera perspectives, allowing players to explore and inspect the environment from multiple viewpoints.

| Camera Perspective | Description |
| --- | --- |
| First-Person | View the environment through the player's eyes. |
| Third-Person | Follow the player from an over-the-shoulder perspective. |
| Top View | View the environment from above. |
| Front View | Inspect the environment from the front. |
| Side View | Inspect the environment from the side. |

The camera system also supports:

- Smooth cinematic transitions
- Automatic object focusing
- Camera shaking
- Camera rolling
- Dynamic field-of-view adjustment
- Automatic room framing
- Camera-dependent visibility of walls and ceilings

---

## 💡 Lighting System

The environments utilize a **Phong lighting model**, implemented through custom GLSL vertex and fragment shaders.

### ☀️ Directional Lighting

Simulates light coming from a specific direction, affecting the entire environment.

### 💡 Point Lighting

Simulates localized light sources such as chandeliers and fireplaces, with distance-based attenuation.

### 🔦 Spotlight

Provides focused illumination with adjustable intensity and smooth transitions between the inner and outer light cones.

The lighting system supports:

- Ambient Lighting
- Diffuse Lighting
- Specular Lighting
- Light Attenuation
- Dynamic Light Intensity
- Light Flickering
- Color Tinting
- Emissive Effects

These techniques are combined to create distinct atmospheres for the normal and horror environments.

---

## 🕹️ Controls

| Input | Action |
| --- | --- |
| W | Move Forward |
| S | Move Backward |
| A | Move Left |
| D | Move Right |
| ↑ / ↓ | Look Up / Down |
| ← / → | Turn Left / Right |
| E | Interact with an Object |
| 1 | Switch to Living Room |
| 2 | Switch to Attic |
| F1 | Top View |
| F2 | Front View |
| F3 | Side View |
| F4 | Toggle First-Person / Third-Person Perspective |
| L | Cycle Spotlight Intensity |
| H | Toggle Horror Mode |
| ESC | Exit the Game |

Camera perspectives can also be selected using the on-screen HUD buttons.

---

## 📐 Computer Graphics Concepts

The project was developed to demonstrate fundamental and advanced concepts covered in a **Computer Graphics** course, including:

- 3D Geometric Transformations
  - Translation
  - Rotation
  - Scaling
  - Composite Transformations
- Homogeneous Coordinates
- Model, View and Projection Matrices
- Perspective Projection
- Texture Mapping
- Phong Illumination
- Vertex and Fragment Shaders
- 3D Model Loading
- Frame-Based Character Animation
- Parametric Animation
- Linear Interpolation
- Vector Mathematics
- Axis-Aligned Bounding Boxes (AABB)
- Depth Testing
- Multisample Anti-Aliasing

Mathematical functions such as sine and cosine are extensively used to generate continuous movement, oscillation, vibration, levitation, and dynamic lighting effects.

---

## 🏗️ Architecture Overview

The project follows a modular, object-oriented architecture that separates rendering, player movement, scene management, lighting, audio, and object interactions.

- **Game** — Manages the main application loop, rendering, and user input.
- **SceneManager** — Handles switching between the living room and attic.
- **LivingScene / AtticScene** — Manage the objects, animations, and lighting of each environment.
- **Player** — Handles movement, orientation, and character animation.
- **Camera** — Manages camera perspectives and cinematic effects.
- **InteractionSystem** — Detects nearby objects and controls interaction sequences.
- **Interactable** — Provides a common interface for interactive objects.
- **LightSetup** — Manages lighting properties and uploads them to the shaders.
- **Audio** — Handles background music and sound effects.
- **HUD** — Displays camera controls, interaction prompts, and the current environment.

---

## 🛠️ Implementation

- **Language:** C++17
- **Graphics API:** OpenGL 4.1 Core Profile
- **Shaders:** GLSL 4.10
- **Window Management & Input:** GLFW
- **OpenGL Function Loading:** GLAD
- **Mathematics:** GLM
- **3D Model Loading:** Assimp
- **Texture Loading:** stb_image
- **Text Rendering:** stb_easy_font
- **Audio:** miniaudio
- **Build System:** CMake

The project was developed as part of a **Computer Graphics** course at the **German University in Cairo (GUC)**.

---

## 📂 Project Structure

```text
Graphics-P2/
├── assets/
│   ├── attic/             # Attic models and textures
│   ├── living/            # Living room models and textures
│   ├── player/            # Player model and animation frames
│   └── audio/             # Music and sound effects
│
├── include/
│   ├── app/               # Application header files
│   ├── assimp/            # Model loading headers
│   ├── glm/               # Mathematics library
│   ├── camera.h
│   ├── model.h
│   ├── mesh.h
│   └── shader.h
│
├── shaders/
│   ├── basic.vert
│   ├── basic.frag
│   ├── lit.vert
│   ├── lit.frag
│   ├── hud.vert
│   └── hud.frag
│
├── src/
│   ├── app/
│   │   ├── Game.cpp
│   │   ├── SceneManager.cpp
│   │   ├── LivingScene.cpp
│   │   ├── AtticScene.cpp
│   │   ├── Player.cpp
│   │   ├── InteractionSystem.cpp
│   │   ├── Lights.cpp
│   │   ├── Transform.cpp
│   │   └── Hud.cpp
│   └── main.cpp
│
├── .vscode/
├── .gitignore
├── CMakeLists.txt
├── build-macos.sh
└── build-windows.sh
```

---

## 🚀 Running the Project

### 1️⃣ Prerequisites

Make sure you have the following installed:

- C++17-compatible compiler
- CMake 3.22 or later
- GLFW 3.3 or later
- Graphics driver supporting OpenGL 4.1

GLAD, GLM, stb_image, stb_easy_font and miniaudio are included in the repository.

Assimp is automatically downloaded and built by CMake if a compatible library is not already available.

An internet connection may be required during the initial build.

### 2️⃣ Clone the Repository

```bash
git clone https://github.com/BelalBassem/Graphics-P2.git
```

Navigate to the project directory:

```bash
cd Graphics-P2
```

### 🍎 Running on macOS

Install the required dependencies using Homebrew:

```bash
brew install cmake glfw assimp
```

If the Xcode Command Line Tools are not already installed:

```bash
xcode-select --install
```

Build and launch the project:

```bash
sh ./build-macos.sh
```

Alternatively, build without launching:

```bash
sh ./build-macos.sh --build-only
```

Run the generated executable:

```bash
./build/HauntedHouse
```

### 🪟 Running on Windows

Make sure you have the following installed:

- MinGW-w64 C/C++ compiler
- CMake
- Ninja
- GLFW compiled for the selected compiler
- A compatible shell such as Git Bash

The Windows build script expects GLFW to be installed at:

```text
%USERPROFILE%/dev-libs/glfw
```

Alternatively, specify its installation directory using the `GLFW_DIR` environment variable.

Build and launch the project:

```bash
sh ./build-windows.sh
```

To build without launching:

```bash
sh ./build-windows.sh --build-only
```

Run the generated executable:

```bash
./build/HauntedHouse.exe
```

**Note:** Always launch the application from the repository root to ensure that the 3D models, textures, shaders, and audio files are loaded correctly.

---

