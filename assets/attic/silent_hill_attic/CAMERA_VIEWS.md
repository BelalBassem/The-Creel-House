# Attic camera models

| Camera | OBJ file | Opening |
| --- | --- | --- |
| First person / third person | `silent_hill_attic_clean.obj` | Original complete room |
| Top | `silent_hill_attic_top.obj` | Both roof slopes and overhead roof supports removed |
| Front | `silent_hill_attic_front.obj` | Positive-Z roof slope and its supports removed |
| Side | `silent_hill_attic_side.obj` | Positive-X gable wall, window framing, and attached trim removed |

The Front and Side openings match the directions currently used in `Camera::follow`: Front looks toward negative Z; Side looks toward negative X.

Load one room variant for the selected camera. Keep drawing the separate interactive objects normally.

All variants retain the original OBJ coordinate system, texture coordinates, normals, and material references. Use the same room transform as the original: scale `0.01`, position `(3.0, -3.28, 0.0)`. They share `silent_hill_attic.mtl` and the existing textures in this directory.

Continue calculating the room bounds from the original complete model; cutaway models can have different geometry bounds. No camera positions or application code were changed.
