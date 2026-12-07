#pragma once
// Include this (instead of glad.h / glfw3.h directly) anywhere you need OpenGL or GLFW.
// It guarantees GLAD is included before GLFW, which is the order they require.
#include <glad.h>
#define GLFW_INCLUDE_NONE
#include <glfw3.h>
