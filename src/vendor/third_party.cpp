// Single place where header-only libraries get their implementation compiled.
// Do NOT define STB_IMAGE_IMPLEMENTATION or TINYOBJLOADER_IMPLEMENTATION anywhere
// else. Just #include "stb_image.h" / "tiny_obj_loader.h" normally in your files.
// (miniaudio's implementation lives in include/miniaudio.c, same as Project 1.)

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
