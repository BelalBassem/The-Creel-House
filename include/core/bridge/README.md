# core/bridge

Each header here includes a teammate's real header when it exists, and a
stand-in from `core/placeholders/` when it doesn't yet:

| Bridge | Real header (owner) | Stand-in |
|---|---|---|
| `Lights.h` | `lighting/Lights.h` (Mazen) | `placeholders/Lights.h` |
| `Camera.h` | `player/Camera.h` (Azar) | `placeholders/Camera.h` |
| `Player.h` | `player/Player.h` (Azar) | `placeholders/Player.h` |
| `Interactable.h` | `player/Interactable.h` (Azar) | `placeholders/Interactable.h` |
| `InteractionSystem.h` | `player/InteractionSystem.h` (Azar) | `placeholders/InteractionSystem.h` |
| `Audio.h` | `audio/Audio.h` (Belal) | `placeholders/Audio.h` |
| `Scenes.h` | `scenes/parlor/ParlorScene.h`, `scenes/nursery/NurseryScene.h` | `placeholders/TestScene.h` |

This lets the engine compile and run on its own before the other parts land,
and switches over automatically when they do: no code changes are needed.
Once every real header is in, the stand-ins are dead code and can be deleted.

The stand-ins follow the README §5 signatures exactly, so code written against
them keeps compiling against the real classes.
