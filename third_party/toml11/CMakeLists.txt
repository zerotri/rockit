project(toml11)
include(FetchContent)
find_package(Git REQUIRED)

FetchContent_Declare( ${PROJECT_NAME}
        GIT_REPOSITORY https://github.com/ToruNiina/toml11
        GIT_TAG main
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(${PROJECT_NAME})
FetchContent_GetProperties(${PROJECT_NAME})

target_link_libraries(${PARENT_PROJECT_NAME} PUBLIC toml11::toml11 )
target_include_directories( ${PARENT_PROJECT_NAME} PUBLIC ${toml11_INCLUDE_DIRS})

