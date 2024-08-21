cmake_minimum_required(VERSION 3.15)
project(rockit)

include(CheckSymbolExists)

enable_testing()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

set(ROCKIT_LIBRARY_DIRS "")
set(ROCKIT_LIBRARIES "")
set(ROCKIT_INCLUDES "")

# third party libraries
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(ROCKIT_PLATFORM "sdl2")
    set(ROCKET_RENDERER "opengl")
    # set_property(TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
     set(ROCKIT_PLATFORM "sdl2")
     set(ROCKET_RENDERER "opengl")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # set(ROCKIT_PLATFORM "sdl2")
    # set(ROCKET_RENDERER "opengl")
endif()

# engine library
set(PROJECT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/actor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/application.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/coroutine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/launcher.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/pointer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/referencecounter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/resource.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/pipeline.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/renderer2d.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/rendertarget.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/math/vec2.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/window.cpp
)

add_subdirectory("third_party/cute_headers")
#add_subdirectory("third_party/nanovg")
add_subdirectory("third_party/zero")
add_subdirectory("third_party/toml11")
add_subdirectory("third_party/tracy")
add_subdirectory("third_party/imgui")
add_subdirectory("third_party/seecs")

add_subdirectory("third_party/doctest")
include_directories(${DOCTEST_INCLUDE_DIR})

if(ROCKIT_PLATFORM STREQUAL "sdl2")
    message("Using Platform: SDL2")
    message("Includes: ${SDL2_INCLUDE_DIRS}")
    add_subdirectory("third_party/sdl2")

    list(APPEND PROJECT_SOURCES
            modules/platform/sdl2/platform_sdl2.cpp
            # modules/platform/sdl2/renderer_sdl2.cpp
    )
    list(APPEND ROCKIT_LIBRARY_DIRS
        ${SDL2_LIBRARY_DIRS}
    )
    list(APPEND ROCKIT_LIBRARIES
        ${SDL2_LIBRARIES}
    )
    list(APPEND ROCKIT_INCLUDES
        ${SDL2_INCLUDE_DIRS}
    )
elseif(ROCKIT_PLATFORM STREQUAL "raylib")
    message("Using Platform: raylib")
    add_subdirectory("third_party/raylib")
    message("Raylib Includes: ${RAYLIB_INCLUDE_DIRS}")

    list(APPEND PROJECT_SOURCES
            modules/platform/raylib/platform_raylib.cpp
            modules/platform/raylib/renderer_raylib.h
            )
    list(APPEND ROCKIT_LIBRARY_DIRS
            ${RAYLIB_LIBRARY_DIRS}
            )
    list(APPEND ROCKIT_LIBRARIES
            ${RAYLIB_LIBRARIES}
            )
    list(APPEND ROCKIT_INCLUDES
            ${RAYLIB_INCLUDE_DIRS}
            )
    list(APPEND ROCKIT_DEPENDS
            raylib
            )
endif()

if(ROCKET_RENDERER STREQUAL "opengl")
    message("Using Renderer: OpenGL")
    add_subdirectory("third_party/opengl")

    list(APPEND PROJECT_SOURCES
            modules/renderer/opengl/renderer_opengl.h
    )
    list(APPEND ROCKIT_LIBRARY_DIRS
            ${OPENGL_LIBRARY_DIR}
            ${GLEW_LIBRARY_DIRS}
    )
    list(APPEND ROCKIT_LIBRARIES
            ${OPENGL_LIBRARIES}
            ${GLEW_LIBRARIES}
    )
    list(APPEND ROCKIT_INCLUDES
            ${OPENGL_INCLUDE_DIRS}
            ${GLEW_INCLUDE_DIRS}
    )

endif()

message("Library dirs: ${ROCKIT_LIBRARY_DIRS}")
message("Libraries: ${ROCKIT_LIBRARIES}")
message("Include dirs: ${ROCKIT_INCLUDES}")

add_library(${PROJECT_NAME} ${PROJECT_SOURCES})
#add_dependencies(${PROJECT_NAME} ${ROCKIT_DEPENDS})
#add_dependencies(${PROJECT_NAME} sdl2 cute_headers) # glew nanovg
set_property(TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/")
set_target_properties(${PROJECT_NAME} PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS ON
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED 17
    CXX_EXTENSIONS ON
)

check_symbol_exists(posix_memalign "stdlib.h" HAVE_POSIX_MEMALIGN_IN_STDLIB)

IF(HAVE_POSIX_MEMALIGN_IN_STDLIB)
    # We need HAVE_POSIX_MEMALIGN for the ifdefs to use posix_memalign
    # We defined HAVE_POSIX_MEMALIGN_IN_STDLIB in order to avoid including in malloc.h
    target_compile_definitions(${PROJECT_NAME} PUBLIC -DHAVE_POSIX_MEMALIGN_IN_STDLIB -DHAVE_POSIX_MEMALIGN)
    MESSAGE("Found posix_memalign in stdlib.h -DHAVE_POSIX_MEMALIGN_IN_STDLIB -DHAVE_POSIX_MEMALIGN")
ENDIF(HAVE_POSIX_MEMALIGN_IN_STDLIB)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_compile_options(${PROJECT_NAME} PUBLIC
        /EHs
    )
endif()

message("compile definitions: ${ROCKIT_DEFINITIONS}")
target_compile_definitions( ${PROJECT_NAME} PUBLIC
        ${ROCKIT_DEFINITIONS}
)

target_include_directories( ${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/modules
    ${CUTE_HEADERS_INCLUDE_DIR}
    ${SEECS_INCLUDE_DIR}
    ${TOML11_INCLUDE_DIR}
    ${ZERO_INCLUDE_DIR}
#    ${NANOVG_INCLUDE_DIR}
    ${ROCKIT_INCLUDES}
)

message("Library dirs: ${ROCKIT_LIBRARY_DIRS}")
target_link_directories(${PROJECT_NAME} PUBLIC
    ${ROCKIT_LIBRARY_DIRS}
)
message("Libraries: ${ROCKIT_LIBRARIES}")
target_link_libraries( ${PROJECT_NAME}
    PUBLIC
    ${ROCKIT_LIBRARIES}
    TracyClient
)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(EXECUTABLE_TYPE "WIN32")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(EXECUTABLE_TYPE "MACOSX_BUNDLE")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(EXECUTABLE_TYPE "")
endif()

add_executable(launcher ${EXECUTABLE_TYPE}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/launcher.cpp
)

target_link_libraries(launcher PUBLIC
        rockit
        )

set_target_properties(launcher PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
        C_EXTENSIONS ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED 17
        CXX_EXTENSIONS ON
        )


# samples
add_subdirectory("samples/demo")
add_subdirectory("samples/editor")
add_subdirectory("samples/test-reloading")
add_subdirectory("samples/underworld")
add_subdirectory( tests )
