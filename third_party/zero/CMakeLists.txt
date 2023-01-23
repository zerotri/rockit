project(zero)
#include(ExternalProject)
#find_package(Git REQUIRED)

#ExternalProject_Add(
#        ${PROJECT_NAME}
#        PREFIX ${CMAKE_BINARY_DIR}/external/cute_headers
#        GIT_REPOSITORY https://github.com/RandyGaul/cute_headers
#        GIT_TAG master
#        TIMEOUT 10
#        CONFIGURE_COMMAND ""
#        BUILD_COMMAND ""
#        INSTALL_COMMAND ""
#        UPDATE_COMMAND ""
#        LOG_DOWNLOAD ON
#)

#ExternalProject_Get_Property(cute_headers source_dir)
set(ZERO_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/ CACHE INTERNAL "Path to include folder for zero")
