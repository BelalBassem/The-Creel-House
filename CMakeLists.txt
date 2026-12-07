cmake_minimum_required(VERSION 3.16)
project(Backrooms LANGUAGES C CXX)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)

# Every .cpp under src/ is picked up automatically, so nobody has to edit this
# file when they add their own source files (fewer merge conflicts).
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(Backrooms
    ${PROJECT_SOURCES}
    include/glad.c
    include/miniaudio.c
)
target_compile_features(Backrooms PRIVATE cxx_std_17)
target_include_directories(Backrooms PRIVATE include)
target_link_libraries(Backrooms PRIVATE glfw OpenGL::GL)

# Absolute paths so assets/shaders load no matter which folder the game is run from.
# Usage:  std::string(ASSET_DIR) + "parlor/piano/piano.obj"
#         std::string(SHADER_DIR) + "lit.frag"
target_compile_definitions(Backrooms PRIVATE
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
    SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/"
    GL_SILENCE_DEPRECATION
)
