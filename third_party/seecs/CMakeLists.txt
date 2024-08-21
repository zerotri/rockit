project(seecs)
include(ExternalProject)
find_package(Git REQUIRED)

ExternalProject_Add(
        ${PROJECT_NAME}
        PREFIX ${CMAKE_BINARY_DIR}/external/seecs
        GIT_REPOSITORY https://github.com/chrischristakis/seecs
        GIT_TAG master
        TIMEOUT 10
        CONFIGURE_COMMAND ""
        BUILD_COMMAND ""
        INSTALL_COMMAND ""
        UPDATE_COMMAND ""
        LOG_DOWNLOAD ON
)

ExternalProject_Get_Property(seecs source_dir)
set(SEECS_INCLUDE_DIR ${source_dir}/ CACHE INTERNAL "Path to include folder for seecs")
