// The ONLY place where single-header libraries get their implementation.
// Everywhere else, just #include the header. Never define these macros in your own files.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
