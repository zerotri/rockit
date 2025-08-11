cmake_minimum_required(VERSION 3.15)
project(rockit)

include(CheckSymbolExists)

# enable_testing()
# enable_language(OBJC)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(PARENT_PROJECT_NAME "${PROJECT_NAME}")
set(MODULES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/modules")

# third party libraries
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(ROCKIT_PLATFORM "sdl")
    set(ROCKET_RENDERER "opengl")
    # set_property(TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
     set(ROCKIT_PLATFORM "sdl")
     set(ROCKET_RENDERER "sdl3_gpu")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
     set(ROCKIT_PLATFORM "sdl")
     set(ROCKET_RENDERER "opengl")
endif()

# engine library
add_library(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/actor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/application.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/coroutine.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/core/launcher.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/pointer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/referencecounter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/resource.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/pipeline.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/renderer2d.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/rendertarget.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/resourcemanager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/math/vec2.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/window.cpp
)

# add_subdirectory("third_party/clay")
add_subdirectory("third_party/cute_headers")
#add_subdirectory("third_party/nanovg")
add_subdirectory("third_party/zero")
add_subdirectory("third_party/toml11")
add_subdirectory("third_party/tracy")
add_subdirectory("third_party/imgui")
add_subdirectory("third_party/seecs")

add_subdirectory("third_party/doctest")
include_directories(${DOCTEST_INCLUDE_DIR})

if(ROCKIT_PLATFORM STREQUAL "sdl")
    message("Using Platform: SDL")
    message("Includes: ${SDL_INCLUDE_DIRS}")
    add_subdirectory("third_party/sdl")

#elseif(ROCKIT_PLATFORM STREQUAL "raylib")
#    message("Using Platform: raylib")
##    add_subdirectory("third_party/raylib")
#
#    target_sources(${PROJECT_NAME} PUBLIC
#            ${MODULES_DIR}/platform/raylib/platform_raylib.cpp
#            ${MODULES_DIR}/platform/raylib/renderer_raylib.h
#    )
endif()

if(ROCKET_RENDERER STREQUAL "opengl")
    message("Using Renderer: OpenGL")
    add_subdirectory("${CMAKE_SOURCE_DIR}/third_party/opengl")
elseif (ROCKET_RENDERER STREQUAL "sdl3_gpu")
    message("Using Renderer: SDL GPU")
#    add_subdirectory("${CMAKE_SOURCE_DIR}/third_party/opengl")
endif()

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

target_include_directories( ${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/modules
)


target_link_libraries( ${PROJECT_NAME} PUBLIC TracyClient)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(EXECUTABLE_TYPE "WIN32")
    target_compile_options(${PROJECT_NAME} PUBLIC
            /EHs
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(EXECUTABLE_TYPE "MACOSX_BUNDLE")
    target_link_libraries(${PROJECT_NAME} PUBLIC "-framework Foundation" "-framework Cocoa" "-framework AppKit")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(EXECUTABLE_TYPE "")
endif()

add_executable(launcher ${EXECUTABLE_TYPE}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/launcher.cpp
)

target_link_libraries(launcher PUBLIC ${PROJECT_NAME} )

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
# add_subdirectory("samples/editor")
# add_subdirectory("samples/test-reloading")
# add_subdirectory("samples/underworld")
# add_subdirectory( tests )
