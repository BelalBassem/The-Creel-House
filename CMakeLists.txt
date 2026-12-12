cmake_minimum_required(VERSION 3.22)
project(HauntedHouse LANGUAGES C CXX)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)

if(NOT MINGW)
    find_package(assimp CONFIG QUIET)
endif()
if(NOT TARGET assimp::assimp)
    message(STATUS "Assimp library not found; using cached source or downloading it (first build needs internet access)")
    include(FetchContent)
    set(FETCHCONTENT_QUIET OFF)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()

    set(BUILD_SHARED_LIBS OFF)
    set(ASSIMP_BUILD_TESTS OFF)
    set(ASSIMP_INSTALL OFF)
    set(ASSIMP_NO_EXPORT ON)
    set(ASSIMP_WARNINGS_AS_ERRORS OFF)
    set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF)
    set(ASSIMP_BUILD_OBJ_IMPORTER ON)
    FetchContent_Declare(assimp
        URL https://codeload.github.com/assimp/assimp/tar.gz/refs/tags/v6.0.6
        URL_HASH SHA256=5f7ed412b76575621df0525a762b31da5874afff352b3a890c6308db4ac7204c
        TIMEOUT 300
        INACTIVITY_TIMEOUT 30
    )
    FetchContent_MakeAvailable(assimp)
    target_compile_options(assimp PRIVATE
        "$<$<COMPILE_LANG_AND_ID:CXX,AppleClang,Clang>:-Wno-unsafe-buffer-usage>"
    )
endif()

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(HauntedHouse
    ${PROJECT_SOURCES}
    include/glad.c
)
target_compile_features(HauntedHouse PRIVATE cxx_std_17)
set_target_properties(HauntedHouse PROPERTIES NO_SYSTEM_FROM_IMPORTED TRUE)
target_include_directories(HauntedHouse PRIVATE
    "$<TARGET_PROPERTY:assimp::assimp,INTERFACE_INCLUDE_DIRECTORIES>"
    include
)
target_link_libraries(HauntedHouse PRIVATE glfw OpenGL::GL assimp::assimp)

target_compile_definitions(HauntedHouse PRIVATE
    GL_SILENCE_DEPRECATION
)

if(MINGW)
    target_link_options(HauntedHouse PRIVATE -static)
endif()
