project(raylib)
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

target_include_directories(${PARENT_PROJECT_NAME} PUBLIC ${raylib_INCLUDE_DIRS} )
target_link_directories(${PARENT_PROJECT_NAME} PUBLIC ${raylib_LIBRARY_DIRS} )
target_link_libraries(${PARENT_PROJECT_NAME} PUBLIC raylib )

add_dependencies(${PARENT_PROJECT_NAME} raylib)

set(ROCKIT_DEFINITIONS "${ROCKIT_DEFINITIONS} ROCKIT_RENDERER_RAYLIB=1" PARENT_SCOPE)