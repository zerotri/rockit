#set(PARENT_PROJECT_NAME "${PROJECT_NAME}")

project(sdl2)
include(ExternalProject)
include(FetchContent)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(SDL2_VERSION "2.0.12")
    set(SDL2_LIBRARY_DIRS "${CMAKE_BINARY_DIR}/external/lib")
    set(SDL2_LIBRARIES "SDL2.lib")
    set(SDL2_INCLUDE_DIRS "${CMAKE_BINARY_DIR}/external/include/")
    message("CMAKE_BINARY_DIR: ${CMAKE_BINARY_DIR}")
    message("CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
    message("PROJECT_BINARY_DIR: ${PROJECT_BINARY_DIR}")
    ExternalProject_Add(
            sdl2
            PREFIX ${CMAKE_BINARY_DIR}/external/
            DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/dl
            URL http://libsdl.org/release/SDL2-devel-${SDL2_VERSION}-VC.zip
            URL_MD5 C2262A2F2D4E8487B75B541BFEE3C2C4
            CONFIGURE_COMMAND ""
            BUILD_COMMAND ""
            INSTALL_COMMAND
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_BINARY_DIR}/external/src/sdl2/lib/x64   ${SDL2_LIBRARY_DIRS}
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_BINARY_DIR}/external/src/sdl2/include   ${SDL2_INCLUDE_DIRS}/SDL2/
            COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_BINARY_DIR}/external/src/sdl2/lib/x64/SDL2.dll   ${CMAKE_BINARY_DIR}/SDL2.dll
    )

    set(SDL2_VERSION "${SDL2_VERSION}" PARENT_SCOPE)
    set(SDL2_LIBRARY_DIRS "${SDL2_LIBRARY_DIRS}" PARENT_SCOPE)
    set(SDL2_LIBRARIES "${SDL2_LIBRARIES}" PARENT_SCOPE)
    set(SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_DIRS}" PARENT_SCOPE)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(SDL_RELEASE "main")
    set(SDL_SHADERCROSS_RELEASE "main")
    set(SDLSHADERCROSS_VENDORED TRUE)
    set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

    FetchContent_Declare( sdl
            GIT_REPOSITORY https://github.com/libsdl-org/SDL
            GIT_TAG "${SDL_RELEASE}"
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
    )

    FetchContent_MakeAvailable(sdl)
    FetchContent_GetProperties(sdl)

    FetchContent_Declare( sdl_shadercross
            GIT_REPOSITORY https://github.com/libsdl-org/SDL_shadercross
            GIT_TAG "${SDL_SHADERCROSS_RELEASE}"
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
    )

    FetchContent_MakeAvailable(sdl_shadercross)
    FetchContent_GetProperties(sdl_shadercross)

    add_dependencies(${PARENT_PROJECT_NAME} SDL3-shared SDL3_shadercross-static)

    target_link_directories(${PARENT_PROJECT_NAME} PUBLIC ${SDL_LIBRARY_DIRS} )
    target_link_libraries(${PARENT_PROJECT_NAME} PUBLIC SDL3-shared SDL3_shadercross-static)

    target_include_directories( ${PARENT_PROJECT_NAME} PUBLIC ${sdl_SOURCE_DIR}/include )
    target_include_directories( ${PARENT_PROJECT_NAME} PUBLIC ${sdl_shadercross_SOURCE_DIR}/include )

    target_sources(${PARENT_PROJECT_NAME} PUBLIC ${MODULES_DIR}/platform/sdl/platform_sdl.cpp )
    target_sources(${PARENT_PROJECT_NAME} PUBLIC ${MODULES_DIR}/renderer/sdl_gpu/renderer_sdl_gpu.cpp )


elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(SDL_RELEASE "main")
    set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

    FetchContent_Declare( sdl
            GIT_REPOSITORY https://github.com/libsdl-org/SDL
            GIT_TAG "${SDL_RELEASE}"
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
    )

    FetchContent_MakeAvailable(sdl)
    FetchContent_GetProperties(sdl)

    #    FetchContent_Declare( glslang
    #            GIT_REPOSITORY https://github.com/KhronosGroup/glslang
    #            GIT_TAG main
    #            GIT_SHALLOW TRUE
    #            GIT_PROGRESS TRUE
    #    )
    #
    #    FetchContent_MakeAvailable(glslang)
    #    FetchContent_GetProperties(glslang)

    target_link_directories(${PARENT_PROJECT_NAME} PUBLIC ${SDL_LIBRARY_DIRS} )
    target_link_libraries(${PARENT_PROJECT_NAME} PUBLIC SDL3-shared )
    target_include_directories( ${PARENT_PROJECT_NAME} PUBLIC ${sdl_SOURCE_DIR}/include )
    target_sources(${PARENT_PROJECT_NAME} PUBLIC ${MODULES_DIR}/platform/sdl/platform_sdl.cpp )
endif()

#set(SDL_INCLUDE_DIRS "${sdl_SOURCE_DIR}/include" PARENT_SCOPE)

message("SDL Includes: ${SDL_INCLUDE_DIRS}")