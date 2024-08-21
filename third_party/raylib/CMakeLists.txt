project(raylib)
#include(ExternalProject)
find_package(Git REQUIRED)
include(FetchContent)

FetchContent_Declare( raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)
FetchContent_GetProperties(raylib)

set(RAYLIB_INCLUDE_DIRS "${raylib_INCLUDE_DIRS}" PARENT_SCOPE)
set(RAYLIB_LIBRARY_DIRS "${raylib_LIBRARY_DIRS}" PARENT_SCOPE)
set(RAYLIB_LIBRARIES "raylib" PARENT_SCOPE)

set(ROCKIT_DEFINITIONS "${ROCKIT_DEFINITIONS} ROCKIT_RENDERER_RAYLIB=1" PARENT_SCOPE)