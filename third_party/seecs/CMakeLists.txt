project(seecs)
include(ExternalProject)
find_package(Git REQUIRED)

FetchContent_Declare( ${PROJECT_NAME}
        GIT_REPOSITORY https://github.com/chrischristakis/seecs
        GIT_TAG master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(${PROJECT_NAME})
FetchContent_GetProperties(${PROJECT_NAME})

target_include_directories(${PARENT_PROJECT_NAME} PUBLIC ${seecs_INCLUDE_DIRS} )
