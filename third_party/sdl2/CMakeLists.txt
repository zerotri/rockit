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
#    set(SDL2_VERSION "2.0.12")
#    set(SDL2_LIBRARIES "SDL2")
#
#    ExternalProject_Add(
#            sdl2
#            PREFIX ${CMAKE_BINARY_DIR}/external/
#            DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/dl
#            GIT_REPOSITORY "https://github.com/libsdl-org/SDL"
#            GIT_TAG "release-${SDL2_VERSION}"
#            INSTALL_DIR "${CMAKE_BINARY_DIR}/external/install/"
#            UPDATE_COMMAND ""
#            CMAKE_ARGS
#            "-DCMAKE_INSTALL_PREFIX:PATH=${CMAKE_BINARY_DIR}/external/install/"
#    )
#
#    ExternalProject_Get_Property(sdl2 SOURCE_DIR)
#    ExternalProject_Get_Property(sdl2 BINARY_DIR)
#    ExternalProject_Get_Property(sdl2 INSTALL_DIR)
#    ExternalProject_Get_Property(sdl2 PREFIX)
#
#    set(SDL2_VERSION "${SDL2_VERSION}" PARENT_SCOPE)
#    set(SDL2_LIBRARY_DIRS "${INSTALL_DIR}/lib" PARENT_SCOPE)
#    set(SDL2_LIBRARIES "${SDL2_LIBRARIES}" PARENT_SCOPE)
#    set(SDL2_INCLUDE_DIRS "${INSTALL_DIR}/include" PARENT_SCOPE)
#    message("SDL2_INCLUDE_DIRS: ${INSTALL_DIR}")

    find_package(PkgConfig)
    pkg_check_modules(SDL2 REQUIRED sdl2)
    if(SDL2_FOUND)
        message("Found SDL2")
        message("SDL2_LIBRARIES: ${SDL2_LIBRARIES}")
        message("SDL2_LIBRARY_DIRS: ${SDL2_LIBRARY_DIRS}")
        message("SDL2_INCLUDE_DIRS: ${SDL2_INCLUDE_DIRS}")
    endif()

elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED sdl2)
endif()

set(SDL2_INCLUDE_DIRS "${SDL2_INCLUDE_DIRS}" PARENT_SCOPE)
set(SDL2_LIBRARY_DIRS "${SDL2_LIBRARY_DIRS}" PARENT_SCOPE)
set(SDL2_LIBRARIES "${SDL2_LIBRARIES}" PARENT_SCOPE)