cmake_minimum_required(VERSION 3.16)
project(Backrooms LANGUAGES C CXX)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(Backrooms src/main.cpp include/glad.c)
target_compile_features(Backrooms PRIVATE cxx_std_17)
target_include_directories(Backrooms PRIVATE include)
target_link_libraries(Backrooms PRIVATE glfw OpenGL::GL)
