cmake_minimum_required(VERSION 3.16)
project(HauntedHouse LANGUAGES C CXX)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)

# Every .cpp under src/ is picked up automatically, so nobody has to edit this
# file when they add their own source files (fewer merge conflicts).
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(HauntedHouse
    ${PROJECT_SOURCES}
    include/glad.c
    include/miniaudio.c
)
target_compile_features(HauntedHouse PRIVATE cxx_std_17)
target_include_directories(HauntedHouse PRIVATE include)
target_link_libraries(HauntedHouse PRIVATE glfw OpenGL::GL)

# Absolute paths so assets/shaders load no matter which folder the game is run from.
# Usage:  std::string(ASSET_DIR) + "parlor/piano/piano.obj"
#         std::string(SHADER_DIR) + "lit.frag"
target_compile_definitions(HauntedHouse PRIVATE
    ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
    SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/"
    GL_SILENCE_DEPRECATION
)

# Windows (MinGW): link the C/C++ runtime statically so the .exe runs outside the dev shell.
if(MINGW)
    target_link_options(HauntedHouse PRIVATE -static)
endif()
