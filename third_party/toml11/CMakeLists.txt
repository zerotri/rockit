project(toml11)
include(ExternalProject)
find_package(Git REQUIRED)

ExternalProject_Add(
        ${PROJECT_NAME}
        PREFIX ${CMAKE_BINARY_DIR}/external/toml11
        GIT_REPOSITORY https://github.com/ToruNiina/toml11
        GIT_TAG master
        TIMEOUT 10
        CONFIGURE_COMMAND ""
        BUILD_COMMAND ""
        INSTALL_COMMAND ""
        UPDATE_COMMAND ""
        LOG_DOWNLOAD ON
)

ExternalProject_Get_Property(toml11 source_dir)
set(TOML11_INCLUDE_DIR ${source_dir}/ CACHE INTERNAL "Path to include folder for toml11 ")
