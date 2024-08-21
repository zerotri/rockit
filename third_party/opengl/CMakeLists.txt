project(opengl)
include(ExternalProject)

message("Project: ${PROJECT_NAME}")

find_package(OpenGL REQUIRED)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    ExternalProject_Add(
            glew
            PREFIX ${CMAKE_BINARY_DIR}/external/glew
            GIT_REPOSITORY https://github.com/nigels-com/glew
            TIMEOUT 10
            LOG_DOWNLOAD ON

            CMAKE_ARGS
            "-DCMAKE_INSTALL_PREFIX=<INSTALL_DIR>"
            "-DCMAKE_BUILD_TYPE=Release"

            CMAKE_CACHE_ARGS
            "-DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}"
            "-DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}"
    )

    ExternalProject_Get_Property(glew INSTALL_DIR)
    set(GLEW_INCLUDE_DIRS ${INSTALL_DIR}/include CACHE INTERNAL "Path to headers for glew")
    set(GLEW_LIBRARIES ${INSTALL_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}GLEW${CMAKE_STATIC_LIBRARY_SUFFIX})
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
#    set(GLEW_LIBRARIES "GLEW")

#    ExternalProject_Add(
#            glew
#            PREFIX ${CMAKE_BINARY_DIR}/external/
#            DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/dl
#            URL "https://sourceforge.net/projects/glew/files/glew/snapshots/glew-20220402.tgz/download"
#            SOURCE_SUBDIR "build/cmake"
#            INSTALL_DIR "${CMAKE_BINARY_DIR}/external/install/"
#            CMAKE_ARGS
#            "-DCMAKE_INSTALL_PREFIX:PATH=${CMAKE_BINARY_DIR}/external/install/"
#    )
#
#    #    add_library(glew STATIC IMPORTED REQUIRED)
#    ##    set_target_properties(glew PROPERTIES IMPORTED_LOCATION ${PROJECT_SOURCE_DIR}/${glew_external_DIR}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}glew32${CMAKE_STATIC_LIBRARY_SUFFIX})
#    #    include_directories(${PROJECT_NAME} ${glew_external_DIR}/include)
#    #    target_link_libraries(${PROJECT_NAME} ${OPENGL_LIBRARIES} glew_external_LIB)
#    #    add_dependencies(${PROJECT_NAME} glew_external)
#
#    ExternalProject_Get_Property(glew SOURCE_DIR)
#    ExternalProject_Get_Property(glew BINARY_DIR)
#    ExternalProject_Get_Property(glew INSTALL_DIR)
#    ExternalProject_Get_Property(glew PREFIX)


#    set(GLEW_VERSION "${GLEW_VERSION}" CACHE INTERNAL "")
#    set(GLEW_LIBRARY_DIRS "${BINARY_DIR} ${OPENGL_LIBRARY_DIR}" CACHE INTERNAL "")
#    set(GLEW_LIBRARIES "${GLEW_LIBRARIES} ${OPENGL_LIBRARIES}" CACHE INTERNAL "")
#    set(GLEW_INCLUDE_DIRS "${INSTALL_DIR}/include ${OPENGL_INCLUDE_DIRS}" CACHE INTERNAL "")

#    find_package(GLEW REQUIRED)
#

    find_package(PkgConfig)
    pkg_check_modules(GLEW REQUIRED glew)
    if(GLEW_FOUND)
        message("Found GLEW")
        message("GLEW_LIBRARIES: ${GLEW_LIBRARIES}")
        message("GLEW_LIBRARY_DIRS: ${GLEW_LIBRARY_DIRS}")
        message("GLEW_INCLUDE_DIRS: ${GLEW_INCLUDE_DIRS}")
        message("OPENGL_LIBRARIES: ${OPENGL_LIBRARIES}")
    endif()
else()
#    find_package(GLEW REQUIRED)
endif()

# https://github.com/nigels-com/glew/releases/download/glew-2.2.0/glew-2.2.0-win32.zip
# find_package(PkgConfig)
# pkg_check_modules(GLEW REQUIRED glew)

message("OPENGL_INCLUDE_DIRS = ${OPENGL_INCLUDE_DIR}")
set(OPENGL_INCLUDE_DIR "${OPENGL_INCLUDE_DIR}" PARENT_SCOPE)
set(GLEW_INCLUDE_DIRS "${GLEW_INCLUDE_DIRS}" PARENT_SCOPE)

# set(OPENGL_LIBRARY_DIR "${OPENGL_LIBRARY_DIR}" PARENT_SCOPE)
set(GLEW_LIBRARY_DIRS "${GLEW_LIBRARY_DIRS}" PARENT_SCOPE)

set(OPENGL_LIBRARIES "${OPENGL_LIBRARIES}" PARENT_SCOPE)
set(GLEW_LIBRARIES "${GLEW_LIBRARIES}" PARENT_SCOPE)

set(ROCKIT_DEFINITIONS "${ROCKIT_DEFINITIONS} ROCKIT_RENDERER_OPENGL=1" PARENT_SCOPE)